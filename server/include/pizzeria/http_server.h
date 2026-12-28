#pragma once
#include "pizzeria/menu_repository.h"
#include <string>

class HttpServer {
public:
    HttpServer(MenuRepository& repo, int port = 8080) noexcept
        : repo_(repo), port_(port) {}

    void start();

private:
    std::string handleRequest(const std::string& rawRequest) const;
    std::string buildHttpResponse(int statusCode, const std::string& statusText, const std::string& jsonBody) const;
    std::string serializeItem(const MenuItem* item) const;

    MenuRepository& repo_;
    int port_ = 8080;
};
