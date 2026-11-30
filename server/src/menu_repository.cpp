#include "pizzeria/menu_repository.h"
#include <algorithm>
#include <stdexcept>

void MenuRepository::add(std::unique_ptr<MenuItem> item) {
    if (!item) {
        throw std::invalid_argument("Нельзя добавить пустой указатель в меню");
    }
    if (count_ >= kMaxItems) {
        throw std::overflow_error("Хранилище меню заполнено");
    }
    if (findById(item->id()) != nullptr) {
        throw std::invalid_argument("Позиция с таким ID уже существует: " + item->id());
    }
    items_.at(count_) = std::move(item);
    ++count_;
}

bool MenuRepository::removeById(const std::string& id) {
    auto beginIt = items_.begin();
    auto endIt = items_.begin() + static_cast<std::ptrdiff_t>(count_);

    auto it = std::find_if(beginIt, endIt, [&id](const auto& item) {
        return item && item->id() == id;
    });

    if (it == endIt) {
        return false;
    }

    // Сдвигаем оставшиеся умные указатели влево и уменьшаем счётчик
    std::move(it + 1, endIt, it);
    --count_;
    items_.at(count_).reset();
    return true;
}

MenuItem* MenuRepository::findById(const std::string& id) {
    auto beginIt = items_.begin();
    auto endIt = items_.begin() + static_cast<std::ptrdiff_t>(count_);

    auto it = std::find_if(beginIt, endIt, [&id](const auto& item) {
        return item && item->id() == id;
    });
    return it != endIt ? it->get() : nullptr;
}

const MenuItem* MenuRepository::findById(const std::string& id) const {
    auto beginIt = items_.begin();
    auto endIt = items_.begin() + static_cast<std::ptrdiff_t>(count_);

    auto it = std::find_if(beginIt, endIt, [&id](const auto& item) {
        return item && item->id() == id;
    });
    return it != endIt ? it->get() : nullptr;
}

std::size_t MenuRepository::findByName(const std::string& query, std::array<const MenuItem*, kMaxItems>& out) const {
    std::size_t foundCount = 0;
    for (std::size_t i = 0; i < count_; ++i) {
        if (items_.at(i)->name().find(query) != std::string::npos) {
            out.at(foundCount++) = items_.at(i).get();
        }
    }
    return foundCount;
}

std::size_t MenuRepository::byKind(const std::string& kind, std::array<const MenuItem*, kMaxItems>& out) const {
    std::size_t foundCount = 0;
    for (std::size_t i = 0; i < count_; ++i) {
        if (items_.at(i)->kind() == kind) {
            out.at(foundCount++) = items_.at(i).get();
        }
    }
    return foundCount;
}

std::size_t MenuRepository::all(std::array<const MenuItem*, kMaxItems>& out) const {
    for (std::size_t i = 0; i < count_; ++i) {
        out.at(i) = items_.at(i).get();
    }
    return count_;
}
