#pragma once
#include "pizzeria/menu_item.h"
#include <array>
#include <cstddef>
#include <memory>
#include <string>

class MenuRepository {
public:
    static constexpr std::size_t kMaxItems = 100;

    MenuRepository() = default;

    MenuRepository(const MenuRepository&) = delete;
    MenuRepository& operator=(const MenuRepository&) = delete;

    void add(std::unique_ptr<MenuItem> item);
    bool removeById(const std::string& id);

    MenuItem* findById(const std::string& id);
    const MenuItem* findById(const std::string& id) const;

    std::size_t findByName(const std::string& query, std::array<const MenuItem*, kMaxItems>& out) const;
    std::size_t byKind(const std::string& kind, std::array<const MenuItem*, kMaxItems>& out) const;
    std::size_t all(std::array<const MenuItem*, kMaxItems>& out) const;

    std::size_t size() const noexcept { return count_; }

private:
    std::array<std::unique_ptr<MenuItem>, kMaxItems> items_{};
    std::size_t count_ = 0;
};
