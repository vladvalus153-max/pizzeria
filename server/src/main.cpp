#include "pizzeria/errors.h"
#include "pizzeria/http_server.h"
#include "pizzeria/menu_repository.h"
#include "pizzeria/menu_storage.h"
#include "pizzeria/response.h"
#include <iostream>

int main() {
    std::cout << "=== Демонстрация перехвата файловых ошибок (замечание к ЛР 6) ===\n";
    try {
        MenuRepository badRepo;
        MenuStorage::load(badRepo, "data/non_existent.json");
    } catch (const PizzeriaError& e) {
        std::cout << "1) Отсутствующий файл -> "
                  << Response::failure(e.status(), e.code(), e.what()).format() << '\n';
    }

    try {
        MenuRepository invalidRepo;
        MenuStorage::load(invalidRepo, "README.md");
    } catch (const PizzeriaError& e) {
        std::cout << "2) Некорректный формат -> "
                  << Response::failure(e.status(), e.code(), e.what()).format() << '\n';
    }

    std::cout << "\n=== Запуск HTTP-сервера (ЛР 7) ===\n";
    try {
        MenuRepository repo;
        MenuStorage::load(repo, "data/menu.json");
        std::cout << "Загружено позиций из data/menu.json: " << repo.size() << "\n\n";

        HttpServer server(repo, 8080);
        server.start();
    } catch (const PizzeriaError& e) {
        std::cout << Response::failure(e.status(), e.code(), e.what()).format() << '\n';
    } catch (const std::exception& e) {
        std::cout << Response::failure(500, "INTERNAL", e.what()).format() << '\n';
    }

    return 0;
}
