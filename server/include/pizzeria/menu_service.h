#pragma once
#include "pizzeria/menu_repository.h"
#include "pizzeria/response.h"
#include <functional>
#include <string>

class MenuService {
public:
    explicit MenuService(MenuRepository& repo) noexcept : repo_(repo) {}

    Response addItem(std::unique_ptr<MenuItem> item);
    Response orderItem(const std::string& id);
    Response removeItem(const std::string& id);
    Response getItem(const std::string& id) const;

private:
    Response execute(const std::function<Response()>& action) const;

    MenuRepository& repo_;
};
