#pragma once
#include <stdexcept>
#include <string>

class PizzeriaError : public std::runtime_error {
public:
    PizzeriaError(int status, std::string code, const std::string& message)
        : std::runtime_error(message), status_(status), code_(std::move(code)) {}
    int status() const noexcept { return status_; }
    const std::string& code() const noexcept { return code_; }
private:
    int status_ = 500;
    std::string code_ = "INTERNAL";
};

class ValidationError : public PizzeriaError {
public:
    explicit ValidationError(const std::string& message) : PizzeriaError(400, "VALIDATION", message) {}
};

class NotFoundError : public PizzeriaError {
public:
    explicit NotFoundError(const std::string& message) : PizzeriaError(404, "NOT_FOUND", message) {}
};

class ConflictError : public PizzeriaError {
public:
    explicit ConflictError(const std::string& message) : PizzeriaError(409, "CONFLICT", message) {}
};
