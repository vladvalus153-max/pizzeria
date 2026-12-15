#include "pizzeria/menu_repository.h"
#include "pizzeria/menu_service.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include <iostream>

int main() {
    MenuRepository repo;
    MenuService service(repo);

    std::cout << "=== 1. Успешное добавление позиций (201) ===\n";
    std::cout << service.addItem(std::make_unique<Pizza>("p-1", "Маргарита", 30, 18.50, 1)).format() << '\n';
    std::cout << service.addItem(std::make_unique<Drink>("d-1", "Кола",      500, 4.50, 5)).format() << '\n';

    std::cout << "\n=== 2. Ошибка валидации: дубликат ID (400) ===\n";
    std::cout << service.addItem(std::make_unique<Snack>("p-1", "Фри", 150, 7.00, 3)).format() << '\n';

    std::cout << "\n=== 3. Ошибка поиска: несуществующий ID (404) ===\n";
    std::cout << service.getItem("unknown-99").format() << '\n';

    std::cout << "\n=== 4. Успешный заказ и конфликт при нехватке (200 -> 409) ===\n";
    std::cout << service.orderItem("p-1").format() << '\n';
    std::cout << service.orderItem("p-1").format() << '\n';

    return 0;
}
