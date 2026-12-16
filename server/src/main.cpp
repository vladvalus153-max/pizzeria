#include "pizzeria/menu_repository.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include <algorithm>
#include <array>
#include <iostream>
#include <ranges>

struct Courier {
    std::string courierId;
    std::string fullName;
    const std::string& id() const noexcept { return courierId; }
};

int main() {
    MenuRepository menuRepo;
    menuRepo.add(std::make_unique<Pizza>("p-1", "Маргарита",       30, 18.50, 5));
    menuRepo.add(std::make_unique<Pizza>("p-2", "Пепперони",       35, 24.90, 3));
    menuRepo.add(std::make_unique<Drink>("d-1", "Кола",           500,  4.50, 10));
    menuRepo.add(std::make_unique<Drink>("d-2", "Морс клюквенный", 1000, 6.00, 4));
    menuRepo.add(std::make_unique<Snack>("s-1", "Картофель фри",  150,  7.20, 6));

    // Второй тип сущности в том же шаблоне Repository<T>
    Repository<Courier, 10> courierRepo;
    courierRepo.add(std::make_unique<Courier>("c-1", "Иван Петров"));

    std::cout << "=== 1. Вывод через оператор << ===\n";
    const MenuItem* p1 = menuRepo.findById("p-1");
    const MenuItem* d1 = menuRepo.findById("d-1");
    if (p1 && d1) {
        std::cout << *p1 << '\n';
        std::cout << *d1 << '\n';

        std::cout << "\n=== 2. Проверка согласованности == и <=> ===\n";
        std::cout << "*p1 == *p1: " << (*p1 == *p1 ? "true" : "false")
                  << ", (*p1 <=> *p1) == 0: " << (((*p1 <=> *p1) == 0) ? "true" : "false") << '\n';
        std::cout << "*d1 < *p1: " << (*d1 < *p1 ? "true" : "false") << '\n';
    }

    std::cout << "\n=== 3. Сортировка по цене (std::ranges::sort) ===\n";
    std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
    std::size_t count = menuRepo.all(list);
    std::ranges::sort(list.begin(), list.begin() + static_cast<std::ptrdiff_t>(count),
                      [](const MenuItem* a, const MenuItem* b) { return *a < *b; });

    for (std::size_t i = 0; i < count; ++i) {
        std::cout << *list.at(i) << '\n';
    }

    std::cout << "\nКурьеров в шаблонном репозитории: " << courierRepo.size() << '\n';

    // Проверка концепта Identifiable:
    // Repository<int> badRepo; // Ошибка компиляции: int не удовлетворяет Identifiable

    return 0;
}
