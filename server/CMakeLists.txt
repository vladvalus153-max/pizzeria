cmake_minimum_required(VERSION 3.20)
project(pizzeria_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    src/main.cpp
    src/menu_item.cpp
    src/pizza.cpp
    src/drink.cpp
    src/snack.cpp
    src/menu_service.cpp
    src/menu_storage.cpp
    src/http_server.cpp
)

target_include_directories(app PRIVATE include third_party)
target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)
