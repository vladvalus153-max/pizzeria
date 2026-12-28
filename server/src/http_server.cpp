#include "pizzeria/http_server.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include "pizzeria/errors.h"
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <array>
#include <iostream>

using json = nlohmann::json;

namespace {

json itemToJson(const MenuItem* item) {
    json obj = {
        {"id", item->id()},
        {"type", item->kind()},
        {"name", item->name()},
        {"price", item->price()},
        {"available", item->available()}
    };

    if (const auto* pizza = dynamic_cast<const Pizza*>(item)) {
        obj["sizeCm"] = pizza->sizeCm();
    } else if (const auto* drink = dynamic_cast<const Drink*>(item)) {
        obj["volumeMl"] = drink->volumeMl();
    } else if (const auto* snack = dynamic_cast<const Snack*>(item)) {
        obj["weightGrams"] = snack->weightGrams();
    }
    return obj;
}

json errorJson(const std::string& code, const std::string& message) {
    return json{{"code", code}, {"message", message}};
}

}

void HttpServer::start() {
    httplib::Server svr;

    svr.set_logger([](const httplib::Request& req, const httplib::Response& res) {
        std::cout << "[HTTP] " << req.method << " " << req.path << " -> " << res.status << std::endl;
    });

    svr.set_pre_routing_handler([](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PATCH, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        if (req.method == "OPTIONS") {
            res.status = 204;
            return httplib::Server::HandlerResponse::Handled;
        }
        return httplib::Server::HandlerResponse::Unhandled;
    });

    svr.set_exception_handler([](const auto&, auto& res, std::exception_ptr ep) {
        try {
            if (ep) std::rethrow_exception(ep);
        } catch (const PizzeriaError& e) {
            res.status = e.status();
            res.set_content(errorJson(e.code(), e.what()).dump(), "application/json; charset=utf-8");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content(errorJson("INTERNAL", e.what()).dump(), "application/json; charset=utf-8");
        } catch (...) {
            res.status = 500;
            res.set_content(errorJson("INTERNAL", "Неизвестная внутренняя ошибка").dump(), "application/json; charset=utf-8");
        }
    });

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        json info = {
            {"service", "Pizzeria C++ HTTP Server"},
            {"endpoints", {
                "/api/health",
                "/api/menu",
                "/api/menu?type=pizza",
                "/api/menu/p-1"
            }}
        };
        res.set_content(info.dump(2), "application/json; charset=utf-8");
    });

    svr.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(json{{"status", "ok"}}.dump(), "application/json; charset=utf-8");
    });

    svr.Get("/api/menu", [this](const httplib::Request& req, httplib::Response& res) {
        std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
        std::size_t count = 0;

        if (req.has_param("type")) {
            count = repo_.byKind(req.get_param_value("type"), list);
        } else {
            count = repo_.all(list);
        }

        json arr = json::array();
        for (std::size_t i = 0; i < count; ++i) {
            arr.push_back(itemToJson(list.at(i)));
        }
        res.set_content(arr.dump(), "application/json; charset=utf-8");
    });

    svr.Get(R"(/api/menu/([^/]+))", [this](const httplib::Request& req, httplib::Response& res) {
        std::string id = req.matches[1];
        const MenuItem* item = repo_.findById(id);
        if (!item) {
            throw NotFoundError("Позиция с ID '" + id + "' не найдена");
        }
        res.set_content(itemToJson(item).dump(), "application/json; charset=utf-8");
    });

    std::cout << "HTTP-сервер (cpp-httplib) запущен на http://localhost:" << port_ << "\n";
    std::cout << "Доступные маршруты:\n"
              << "  GET http://localhost:" << port_ << "/api/health\n"
              << "  GET http://localhost:" << port_ << "/api/menu\n"
              << "  GET http://localhost:" << port_ << "/api/menu?type=pizza\n"
              << "  GET http://localhost:" << port_ << "/api/menu/p-1\n"
              << "Нажмите Ctrl+C для остановки...\n";
    svr.listen("0.0.0.0", port_);
}
