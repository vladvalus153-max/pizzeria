#pragma once
#include <compare>
#include <ostream>
#include <string>

class MenuItem {
public:
    MenuItem(std::string id, std::string name, double price, int available);
    virtual ~MenuItem() = default;

    MenuItem(const MenuItem&) = delete;
    MenuItem& operator=(const MenuItem&) = delete;

    const std::string& id()   const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }
    double price()            const noexcept { return price_; }
    int available()           const noexcept { return available_; }

    bool orderOne();
    void restock(int count);

    virtual std::string kind() const = 0;
    virtual std::string describe() const;

    bool operator==(const MenuItem& other) const noexcept {
        return price_ == other.price_ && id_ == other.id_;
    }

    std::partial_ordering operator<=>(const MenuItem& other) const noexcept {
        if (auto cmp = price_ <=> other.price_; cmp != 0) {
            return cmp;
        }
        return id_ <=> other.id_;
    }

private:
    std::string id_;
    std::string name_;
    double price_ = 0.0;
    int available_ = 0;
};

std::ostream& operator<<(std::ostream& os, const MenuItem& item);
