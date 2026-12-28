#include "pizzeria/http_server.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include "pizzeria/errors.h"
#include "pizzeria/response.h"
#include <array>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <sys/socket.h>
#include <unistd.h>

std::string HttpServer::serializeItem(const MenuItem* item) const {
    std::ostringstream out;
    out << "{"
        << "\"id\":\"" << item->id() << "\","
        << "\"type\":\"" << item->kind() << "\","
        << "\"name\":\"" << item->name() << "\",";

    if (const auto* pizza = dynamic_cast<const Pizza*>(item)) {
        out << "\"sizeCm\":" << pizza->sizeCm() << ",";
    } else if (const auto* drink = dynamic_cast<const Drink*>(item)) {
        out << "\"volumeMl\":" << drink->volumeMl() << ",";
    } else if (const auto* snack = dynamic_cast<const Snack*>(item)) {
        out << "\"weightGrams\":" << snack->weightGrams() << ",";
    }

    out << "\"price\":" << std::fixed << std::setprecision(2) << item->price() << ","
        << "\"available\":" << item->available()
        << "}";
    return out.str();
}

std::string HttpServer::buildHttpResponse(int statusCode, const std::string& statusText, const std::string& jsonBody) const {
    std::ostringstream res;
    res << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n"
        << "Content-Type: application/json; charset=utf-8\r\n"
        << "Access-Control-Allow-Origin: *\r\n"
        << "Access-Control-Allow-Methods: GET, POST, PATCH, DELETE, OPTIONS\r\n"
        << "Access-Control-Allow-Headers: Content-Type\r\n"
        << "Content-Length: " << jsonBody.size() << "\r\n"
        << "Connection: close\r\n\r\n"
        << jsonBody;
    return res.str();
}

std::string HttpServer::handleRequest(const std::string& rawRequest) const {
    std::istringstream reqStream(rawRequest);
    std::string method, target;
    reqStream >> method >> target;

    if (method == "OPTIONS") {
        return buildHttpResponse(204, "No Content", "");
    }

    if (method != "GET") {
        return buildHttpResponse(405, "Method Not Allowed",
            Response::failure(405, "METHOD_NOT_ALLOWED", "Поддерживается только GET").format());
    }

    std::string path = target;
    std::string query;
    if (auto qPos = target.find('?'); qPos != std::string::npos) {
        path = target.substr(0, qPos);
        query = target.substr(qPos + 1);
    }

    if (path == "/api/health") {
        return buildHttpResponse(200, "OK", "{\"status\":\"ok\"}");
    }

    if (path == "/api/menu") {
        std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
        std::size_t count = 0;

        if (query.rfind("type=", 0) == 0) {
            std::string typeFilter = query.substr(5);
            count = repo_.byKind(typeFilter, list);
        } else {
            count = repo_.all(list);
        }

        std::ostringstream json;
        json << "[";
        for (std::size_t i = 0; i < count; ++i) {
            json << serializeItem(list.at(i)) << (i + 1 < count ? "," : "");
        }
        json << "]";
        return buildHttpResponse(200, "OK", json.str());
    }

    if (path.rfind("/api/menu/", 0) == 0) {
        std::string id = path.substr(10);
        const MenuItem* item = repo_.findById(id);
        if (!item) {
            return buildHttpResponse(404, "Not Found",
                Response::failure(404, "NOT_FOUND", "Позиция с ID '" + id + "' не найдена").format());
        }
        return buildHttpResponse(200, "OK", serializeItem(item));
    }

    return buildHttpResponse(404, "Not Found",
        Response::failure(404, "NOT_FOUND", "Маршрут не найден: " + path).format());
}

void HttpServer::start() {
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        throw std::runtime_error("Не удалось создать сокет");
    }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(static_cast<uint16_t>(port_));

    if (bind(serverFd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        close(serverFd);
        throw std::runtime_error("Порт " + std::to_string(port_) + " уже занят");
    }

    if (listen(serverFd, 10) < 0) {
        close(serverFd);
        throw std::runtime_error("Ошибка при прослушивании порта");
    }

    std::cout << "HTTP-сервер пиццерии запущен на http://localhost:" << port_ << "\n";
    std::cout << "Доступные маршруты:\n"
              << "  GET http://localhost:" << port_ << "/api/health\n"
              << "  GET http://localhost:" << port_ << "/api/menu\n"
              << "  GET http://localhost:" << port_ << "/api/menu?type=pizza\n"
              << "  GET http://localhost:" << port_ << "/api/menu/p-1\n"
              << "Нажмите Ctrl+C для остановки...\n\n";

    while (true) {
        int clientFd = accept(serverFd, nullptr, nullptr);
        if (clientFd < 0) continue;

        char buffer[4096] = {0};
        ssize_t bytesRead = read(clientFd, buffer, sizeof(buffer) - 1);
        if (bytesRead > 0) {
            std::string rawReq(buffer, static_cast<std::size_t>(bytesRead));
            std::string firstLine = rawReq.substr(0, rawReq.find('\r'));
            std::cout << "[REQ] " << firstLine << '\n';

            std::string response = handleRequest(rawReq);
            send(clientFd, response.c_str(), response.size(), 0);
        }
        close(clientFd);
    }
}
