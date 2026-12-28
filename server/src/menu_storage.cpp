#include "pizzeria/menu_storage.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include "pizzeria/errors.h"
#include <nlohmann/json.hpp>
#include <array>
#include <fstream>

using json = nlohmann::json;

void MenuStorage::save(const MenuRepository& repo, const std::string& filePath) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw NotFoundError("Не удалось открыть файл для записи: " + filePath);
    }

    std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
    std::size_t count = repo.all(list);

    json arr = json::array();
    for (std::size_t i = 0; i < count; ++i) {
        const MenuItem* item = list.at(i);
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
        arr.push_back(obj);
    }

    out << arr.dump(2) << '\n';
}

void MenuStorage::load(MenuRepository& repo, const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in.is_open()) {
        throw NotFoundError("Файл меню не найден: " + filePath);
    }

    json data;
    try {
        in >> data;
    } catch (const json::parse_error& e) {
        throw ValidationError(std::string("Ошибка разбора JSON: ") + e.what());
    }

    if (!data.is_array()) {
        throw ValidationError("Ожидался JSON-массив позиций меню");
    }

    for (const auto& obj : data) {
        if (!obj.is_object() || !obj.contains("id") || !obj.contains("type") ||
            !obj.contains("name") || !obj.contains("price") || !obj.contains("available")) {
            throw ValidationError("В JSON-объекте отсутствуют обязательные поля");
        }

        std::string id = obj.at("id").get<std::string>();
        std::string itemType = obj.at("type").get<std::string>();
        std::string name = obj.at("name").get<std::string>();
        double price = obj.at("price").get<double>();
        int available = obj.at("available").get<int>();

        if (itemType == "pizza") {
            if (!obj.contains("sizeCm")) throw ValidationError("Для пиццы не указан sizeCm");
            repo.add(std::make_unique<Pizza>(id, name, obj.at("sizeCm").get<int>(), price, available));
        } else if (itemType == "drink") {
            if (!obj.contains("volumeMl")) throw ValidationError("Для напитка не указан volumeMl");
            repo.add(std::make_unique<Drink>(id, name, obj.at("volumeMl").get<int>(), price, available));
        } else if (itemType == "snack") {
            if (!obj.contains("weightGrams")) throw ValidationError("Для закуски не указан weightGrams");
            repo.add(std::make_unique<Snack>(id, name, obj.at("weightGrams").get<int>(), price, available));
        } else {
            throw ValidationError("Неизвестный тип позиции в JSON: " + itemType);
        }
    }
}
