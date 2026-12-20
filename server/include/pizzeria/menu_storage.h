#pragma once
#include "pizzeria/menu_repository.h"
#include <string>

class MenuStorage {
public:
    static void save(const MenuRepository& repo, const std::string& filePath);
    static void load(MenuRepository& repo, const std::string& filePath);
};
