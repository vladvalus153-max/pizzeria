#include "pizzeria/menu_repository.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include <iostream>

int main() {
    MenuRepository repo;
    repo.add(std::make_unique<Pizza>("p-1", "Маргарита",       30, 18.50, 5));
    repo.add(std::make_unique<Pizza>("p-2", "Пепперони",       35, 24.90, 3));
    repo.add(std::make_unique<Drink>("d-1", "Кола",           500,  4.50, 10));
    repo.add(std::make_unique<Drink>("d-2", "Морс клюквенный", 1000, 6.00, 4));
    repo.add(std::make_unique<Snack>("s-1", "Картофель фри",  150,  7.20, 6));

    std::cout << "=== Все позиции в репозитории (" << repo.size() << " шт.) ===\n";
    for (const auto* item : repo.all()) {
        std::cout << item->describe() << '\n';
    }

    std::cout << "\n=== Фильтр по категории 'pizza' ===\n";
    for (const auto* item : repo.byKind("pizza")) {
        std::cout << item->describe() << '\n';
    }

    std::cout << "\n=== Поиск по названию 'Кола' ===\n";
    for (const auto* item : repo.findByName("Кола")) {
        std::cout << item->describe() << '\n';
    }

    if (MenuItem* found = repo.findById("p-2")) {
        found->orderOne();
        std::cout << "\nПосле заказа 'p-2': " << found->describe() << '\n';
    }

    std::cout << "\nУдаление 's-1': " << (repo.removeById("s-1") ? "удалено" : "не найдено") << '\n';
    std::cout << "Осталось позиций в меню: " << repo.size() << '\n';

    return 0;
}
