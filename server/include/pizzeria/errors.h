#pragma once
#include <stdexcept>
#include <string>

class PizzeriaError : public std::runtime_error {
public:
    PizzeriaError(int status, const std::string& message)
        : std::runtime_error(message), status_(status) {}

    int status() const noexcept { return status_; }

private:
    int status_ = 500;
};

class ValidationError : public PizzeriaError {
public:
    explicit ValidationError(const std::string& message)
        : PizzeriaError(400, message) {}
};

class NotFoundError : public PizzeriaError {
public:
    explicit NotFoundError(const std::string& message)
        : PizzeriaError(404, message) {}
};

class ConflictError : public PizzeriaError {
public:
    explicit ConflictError(const std::string& message)
        : PizzeriaError(409, message) {}
};
