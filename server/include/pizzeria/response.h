#pragma once
#include <sstream>
#include <string>

struct Response {
    bool ok = true;
    int status = 200;
    std::string code;
    std::string body;

    static Response success(std::string data, int httpStatus = 200) {
        return Response{true, httpStatus, "", std::move(data)};
    }

    static Response failure(int httpStatus, std::string errorCode, std::string message) {
        return Response{false, httpStatus, std::move(errorCode), std::move(message)};
    }

    std::string format() const {
        std::ostringstream out;
        if (ok) {
            out << "{\"ok\": true, \"status\": " << status
                << ", \"data\": \"" << body << "\"}";
        } else {
            out << "{\"code\": \"" << code << "\", \"message\": \"" << body << "\"}";
        }
        return out.str();
    }
};
