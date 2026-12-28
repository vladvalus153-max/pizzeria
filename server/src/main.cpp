#include "pizzeria/errors.h"
#include "pizzeria/http_server.h"
#include "pizzeria/menu_repository.h"
#include "pizzeria/menu_storage.h"
#include "pizzeria/response.h"
#include <cstdlib>
#include <iostream>

int main() {
    int port = 8080;
    if (const char* envPort = std::getenv("PORT")) {
        port = std::stoi(envPort);
    }

    try {
        MenuRepository repo;
        MenuStorage::load(repo, "data/menu.json");
        std::cout << "Загружено позиций из data/menu.json: " << repo.size() << "\n";

        HttpServer server(repo, port);
        server.start();
    } catch (const PizzeriaError& e) {
        std::cout << Response::failure(e.status(), e.code(), e.what()).format() << '\n';
    } catch (const std::exception& e) {
        std::cout << Response::failure(500, "INTERNAL", e.what()).format() << '\n';
    }

    return 0;
}
