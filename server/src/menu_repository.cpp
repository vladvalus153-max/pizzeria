#include "pizzeria/menu_repository.h"
#include <algorithm>
#include <stdexcept>

void MenuRepository::add(std::unique_ptr<MenuItem> item) {
    if (!item) {
        throw std::invalid_argument("Нельзя добавить пустой указатель в меню");
    }
    if (findById(item->id()) != nullptr) {
        throw std::invalid_argument("Позиция с таким ID уже существует: " + item->id());
    }
    items_.push_back(std::move(item));
}

bool MenuRepository::removeById(const std::string& id) {
    const auto erased = std::erase_if(items_, [&id](const auto& item) {
        return item->id() == id;
    });
    return erased > 0;
}

MenuItem* MenuRepository::findById(const std::string& id) {
    auto it = std::ranges::find_if(items_, [&id](const auto& item) {
        return item->id() == id;
    });
    return it != items_.end() ? it->get() : nullptr;
}

const MenuItem* MenuRepository::findById(const std::string& id) const {
    auto it = std::ranges::find_if(items_, [&id](const auto& item) {
        return item->id() == id;
    });
    return it != items_.end() ? it->get() : nullptr;
}

std::vector<const MenuItem*> MenuRepository::findByName(const std::string& query) const {
    std::vector<const MenuItem*> result;
    for (const auto& item : items_) {
        if (item->name().find(query) != std::string::npos) {
            result.push_back(item.get());
        }
    }
    return result;
}

std::vector<const MenuItem*> MenuRepository::byKind(const std::string& kind) const {
    std::vector<const MenuItem*> result;
    for (const auto& item : items_) {
        if (item->kind() == kind) {
            result.push_back(item.get());
        }
    }
    return result;
}

std::vector<const MenuItem*> MenuRepository::all() const {
    std::vector<const MenuItem*> result;
    result.reserve(items_.size());
    for (const auto& item : items_) {
        result.push_back(item.get());
    }
    return result;
}
