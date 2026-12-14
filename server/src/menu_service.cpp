#include "pizzeria/menu_service.h"
#include "pizzeria/errors.h"

Response MenuService::execute(const std::function<Response()>& action) const {
    try {
        return action();
    } catch (const PizzeriaError& e) {
        return Response::failure(e.status(), e.what());
    } catch (const std::invalid_argument& e) {
        return Response::failure(400, e.what());
    } catch (const std::exception& e) {
        return Response::failure(500, std::string("Внутренняя ошибка сервера: ") + e.what());
    }
}

Response MenuService::addItem(std::unique_ptr<MenuItem> item) {
    return execute([this, &item]() {
        std::string info = item ? item->describe() : "";
        repo_.add(std::move(item));
        return Response::success("Добавлено: " + info, 201);
    });
}

Response MenuService::orderItem(const std::string& id) {
    return execute([this, &id]() {
        MenuItem* item = repo_.findById(id);
        if (!item) {
            throw NotFoundError("Позиция с ID '" + id + "' не найдена");
        }
        if (!item->orderOne()) {
            throw ConflictError("Позиция '" + item->name() + "' закончилась на кухне");
        }
        return Response::success("Заказ оформлен: " + item->describe(), 200);
    });
}

Response MenuService::removeItem(const std::string& id) {
    return execute([this, &id]() {
        if (!repo_.removeById(id)) {
            throw NotFoundError("Невозможно удалить: ID '" + id + "' не найден");
        }
        return Response::success("Позиция '" + id + "' удалена из меню", 200);
    });
}

Response MenuService::getItem(const std::string& id) const {
    return execute([this, &id]() {
        const MenuItem* item = repo_.findById(id);
        if (!item) {
            throw NotFoundError("Позиция с ID '" + id + "' не найдена");
        }
        return Response::success(item->describe(), 200);
    });
}
