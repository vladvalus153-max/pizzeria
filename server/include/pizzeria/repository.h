#pragma once
#include "pizzeria/errors.h"
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <memory>
#include <string>

// Концепт C++20: тип T обязан иметь метод id(), возвращающий строку
template <typename T>
concept Identifiable = requires(const T& obj) {
    { obj.id() } -> std::convertible_to<std::string>;
};

// Шаблонное хранилище в памяти без std::vector
template <Identifiable T, std::size_t MaxItems = 100>
class Repository {
public:
    static constexpr std::size_t kMaxItems = MaxItems;

    Repository() = default;
    Repository(const Repository&) = delete;
    Repository& operator=(const Repository&) = delete;

    void add(std::unique_ptr<T> item) {
        if (!item) {
            throw ValidationError("Нельзя добавить пустой указатель в хранилище");
        }
        if (count_ >= kMaxItems) {
            throw ConflictError("Хранилище заполнено");
        }
        if (findById(item->id()) != nullptr) {
            throw ValidationError("Объект с таким ID уже существует: " + item->id());
        }
        items_.at(count_) = std::move(item);
        ++count_;
    }

    bool removeById(const std::string& id) {
        auto beginIt = items_.begin();
        auto endIt = items_.begin() + static_cast<std::ptrdiff_t>(count_);

        auto it = std::find_if(beginIt, endIt, [&id](const auto& item) {
            return item && item->id() == id;
        });

        if (it == endIt) {
            return false;
        }

        std::move(it + 1, endIt, it);
        --count_;
        items_.at(count_).reset();
        return true;
    }

    T* findById(const std::string& id) {
        auto beginIt = items_.begin();
        auto endIt = items_.begin() + static_cast<std::ptrdiff_t>(count_);

        auto it = std::find_if(beginIt, endIt, [&id](const auto& item) {
            return item && item->id() == id;
        });
        return it != endIt ? it->get() : nullptr;
    }

    const T* findById(const std::string& id) const {
        auto beginIt = items_.begin();
        auto endIt = items_.begin() + static_cast<std::ptrdiff_t>(count_);

        auto it = std::find_if(beginIt, endIt, [&id](const auto& item) {
            return item && item->id() == id;
        });
        return it != endIt ? it->get() : nullptr;
    }

    template <typename Predicate>
    std::size_t filter(Predicate pred, std::array<const T*, kMaxItems>& out) const {
        std::size_t foundCount = 0;
        for (std::size_t i = 0; i < count_; ++i) {
            if (pred(*items_.at(i))) {
                out.at(foundCount++) = items_.at(i).get();
            }
        }
        return foundCount;
    }

    std::size_t all(std::array<const T*, kMaxItems>& out) const {
        for (std::size_t i = 0; i < count_; ++i) {
            out.at(i) = items_.at(i).get();
        }
        return count_;
    }

    std::size_t size() const noexcept { return count_; }

private:
    std::array<std::unique_ptr<T>, kMaxItems> items_{};
    std::size_t count_ = 0;
};
