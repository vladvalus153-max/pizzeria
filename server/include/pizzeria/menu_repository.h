#pragma once
#include "pizzeria/menu_item.h"
#include <memory>
#include <string>
#include <vector>

class MenuRepository {
public:
    MenuRepository() = default;

    MenuRepository(const MenuRepository&) = delete;
    MenuRepository& operator=(const MenuRepository&) = delete;

    void add(std::unique_ptr<MenuItem> item);
    bool removeById(const std::string& id);

    MenuItem* findById(const std::string& id);
    const MenuItem* findById(const std::string& id) const;

    std::vector<const MenuItem*> findByName(const std::string& query) const;
    std::vector<const MenuItem*> byKind(const std::string& kind) const;
    std::vector<const MenuItem*> all() const;

    std::size_t size() const noexcept { return items_.size(); }

private:
    std::vector<std::unique_ptr<MenuItem>> items_;
};
