#include "pizzeria/menu_storage.h"
#include "pizzeria/pizza.h"
#include "pizzeria/drink.h"
#include "pizzeria/snack.h"
#include "pizzeria/errors.h"
#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace {

std::string extractString(const std::string& obj, const std::string& key) {
    std::string pattern = "\"" + key + "\"";
    auto pos = obj.find(pattern);
    if (pos == std::string::npos) return "";
    pos = obj.find(':', pos + pattern.size());
    if (pos == std::string::npos) return "";
    auto firstQuote = obj.find('"', pos + 1);
    if (firstQuote == std::string::npos) return "";
    auto secondQuote = obj.find('"', firstQuote + 1);
    if (secondQuote == std::string::npos) return "";
    return obj.substr(firstQuote + 1, secondQuote - firstQuote - 1);
}

double extractNumber(const std::string& obj, const std::string& key) {
    std::string pattern = "\"" + key + "\"";
    auto pos = obj.find(pattern);
    if (pos == std::string::npos) {
        throw ValidationError("В JSON отсутствует обязательное поле: " + key);
    }
    pos = obj.find(':', pos + pattern.size());
    if (pos == std::string::npos) {
        throw ValidationError("Некорректный формат поля: " + key);
    }
    std::size_t start = obj.find_first_of("-0123456789.", pos + 1);
    if (start == std::string::npos) {
        throw ValidationError("Ожидалось число для поля: " + key);
    }
    return std::stod(obj.substr(start));
}

}

void MenuStorage::save(const MenuRepository& repo, const std::string& filePath) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw NotFoundError("Не удалось открыть файл для записи: " + filePath);
    }

    std::array<const MenuItem*, MenuRepository::kMaxItems> list{};
    std::size_t count = repo.all(list);

    out << "[\n";
    for (std::size_t i = 0; i < count; ++i) {
        const MenuItem* item = list.at(i);
        out << "  { "
            << "\"id\": \"" << item->id() << "\", "
            << "\"type\": \"" << item->kind() << "\", "
            << "\"name\": \"" << item->name() << "\", ";

        if (const auto* pizza = dynamic_cast<const Pizza*>(item)) {
            out << "\"sizeCm\": " << pizza->sizeCm() << ", ";
        } else if (const auto* drink = dynamic_cast<const Drink*>(item)) {
            out << "\"volumeMl\": " << drink->volumeMl() << ", ";
        } else if (const auto* snack = dynamic_cast<const Snack*>(item)) {
            out << "\"weightGrams\": " << snack->weightGrams() << ", ";
        }

        out << "\"price\": " << std::fixed << std::setprecision(2) << item->price() << ", "
            << "\"available\": " << item->available()
            << " }" << (i + 1 < count ? "," : "") << "\n";
    }
    out << "]\n";
}

void MenuStorage::load(MenuRepository& repo, const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in.is_open()) {
        throw NotFoundError("Файл меню не найден: " + filePath);
    }

    std::ostringstream buffer;
    buffer << in.rdbuf();
    std::string content = buffer.str();

    std::size_t pos = 0;
    while ((pos = content.find('{', pos)) != std::string::npos) {
        std::size_t end = content.find('}', pos);
        if (end == std::string::npos) {
            throw ValidationError("Повреждённый JSON: не закрыта фигурная скобка");
        }

        std::string obj = content.substr(pos, end - pos + 1);
        std::string id = extractString(obj, "id");
        std::string itemType = extractString(obj, "type");
        std::string name = extractString(obj, "name");
        double price = extractNumber(obj, "price");
        int available = static_cast<int>(extractNumber(obj, "available"));

        if (itemType == "pizza") {
            int sizeCm = static_cast<int>(extractNumber(obj, "sizeCm"));
            repo.add(std::make_unique<Pizza>(id, name, sizeCm, price, available));
        } else if (itemType == "drink") {
            int volumeMl = static_cast<int>(extractNumber(obj, "volumeMl"));
            repo.add(std::make_unique<Drink>(id, name, volumeMl, price, available));
        } else if (itemType == "snack") {
            int weightGrams = static_cast<int>(extractNumber(obj, "weightGrams"));
            repo.add(std::make_unique<Snack>(id, name, weightGrams, price, available));
        } else {
            throw ValidationError("Неизвестный тип позиции в JSON: " + itemType);
        }

        pos = end + 1;
    }
}
