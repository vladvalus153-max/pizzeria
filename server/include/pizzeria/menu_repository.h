#pragma once
#include "pizzeria/menu_item.h"
#include "pizzeria/repository.h"

class MenuRepository : public Repository<MenuItem, 100> {
public:
    std::size_t findByName(const std::string& query, std::array<const MenuItem*, kMaxItems>& out) const {
        return filter([&query](const MenuItem& item) {
            return item.name().find(query) != std::string::npos;
        }, out);
    }

    std::size_t byKind(const std::string& kind, std::array<const MenuItem*, kMaxItems>& out) const {
        return filter([&kind](const MenuItem& item) {
            return item.kind() == kind;
        }, out);
    }
};
