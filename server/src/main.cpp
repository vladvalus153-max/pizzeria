#include "pizzeria/errors.h"
#include "pizzeria/menu_repository.h"
#include "pizzeria/menu_service.h"
#include "pizzeria/menu_storage.h"
#include "pizzeria/response.h"
#include <array>
#include <iostream>

int main() {
    const std::string menuPath = "data/menu.json";

    try {
        MenuRepository repo;
        MenuStorage::load(repo, menuPath);
        std::cout << "=== 1. Загружено из " << menuPath << " (" << repo.size() << " поз.) ===\n";

        MenuService service(repo);
        std::cout << "\n=== 2. Оформляем заказ на 'p-1' (Маргарита) ===\n";
        std::cout << service.orderItem("p-1").format() << '\n';

        MenuStorage::save(repo, menuPath);
        std::cout << "\n=== 3. Обновлённое меню сохранено в " << menuPath << " ===\n";

        MenuRepository reloadedRepo;
        MenuStorage::load(reloadedRepo, menuPath);
        std::cout << "\n=== 4. Проверка после повторной загрузки из файла ===\n";
        std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
        std::size_t count = reloadedRepo.all(list);
        for (std::size_t i = 0; i < count; ++i) {
            std::cout << *list.at(i) << '\n';
        }
    } catch (const PizzeriaError& e) {
        std::cout << Response::failure(e.status(), e.code(), e.what()).format() << '\n';
    } catch (const std::exception& e) {
        std::cout << Response::failure(500, "INTERNAL", e.what()).format() << '\n';
    }

    return 0;
}
