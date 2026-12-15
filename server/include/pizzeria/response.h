#pragma once
#include <sstream>
#include <string>

struct Response {
    bool ok = true;
    int status = 200;
    std::string body;
    std::string error;

    static Response success(std::string data, int code = 200) {
        return Response{true, code, std::move(data), ""};
    }

    static Response failure(int code, std::string message) {
        return Response{false, code, "", std::move(message)};
    }

    std::string format() const {
        std::ostringstream out;
        if (ok) {
            out << "{\"ok\": true, \"status\": " << status
                << ", \"data\": \"" << body << "\"}";
        } else {
            out << "{\"ok\": false, \"status\": " << status
                << ", \"error\": \"" << error << "\"}";
        }
        return out.str();
    }
};
