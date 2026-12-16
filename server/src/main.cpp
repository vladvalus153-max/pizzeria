#include "pizzeria/menu_repository.h"
#include "pizzeria/menu_service.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include <algorithm>
#include <array>
#include <iostream>

int main() {
    MenuRepository repo;
    repo.add(std::make_unique<Pizza>("p-1", "Маргарита",       30, 18.50, 5));
    repo.add(std::make_unique<Pizza>("p-2", "Пепперони",       35, 24.90, 3));
    repo.add(std::make_unique<Drink>("d-1", "Кола",           500,  4.50, 10));
    repo.add(std::make_unique<Snack>("s-1", "Картофель фри",  150,  7.20, 6));

    std::cout << "=== 1. Вывод через перегруженный оператор << ===\n";
    const MenuItem* p1 = repo.findById("p-1");
    const MenuItem* d1 = repo.findById("d-1");
    if (p1 && d1) {
        std::cout << *p1 << '\n';
        std::cout << *d1 << '\n';

        std::cout << "\n=== 2. Сравнение операторами == и < ===\n";
        std::cout << "p-1 == d-1: " << (*p1 == *d1 ? "да" : "нет") << '\n';
        std::cout << "d-1 дешевле p-1 (*d1 < *p1): " << (*d1 < *p1 ? "да" : "нет") << '\n';
    }

    std::cout << "\n=== 3. Сортировка по цене (использует operator<) ===\n";
    std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
    std::size_t count = repo.all(list);
    std::sort(list.begin(), list.begin() + static_cast<std::ptrdiff_t>(count),
              [](const MenuItem* a, const MenuItem* b) { return *a < *b; });

    for (std::size_t i = 0; i < count; ++i) {
        std::cout << *list.at(i) << '\n';
    }

    return 0;
}
