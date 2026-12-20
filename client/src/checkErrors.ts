/*
  Временный проверочный файл: он создаёт подставные ответы сервера с 
  разными статусами и печатает в консоль

  1) В "client/src/main.tsx" раскомментировать: import "./checkErrors";
  2) Обновить страницу, нажать F12
*/

import { ApiError } from "./api/ApiError";
import { describeApiError } from "./api/describeApiError";

// Подставные ответы сервера с разными статусами
const samples = [
  new Response(JSON.stringify({ code: "VALIDATION", message: "Позиция с таким ID уже существует: p-1" }), { status: 400 }),
  new Response(JSON.stringify({ code: "NOT_FOUND", message: "Позиция с ID 'unknown-99' не найдена" }), { status: 404 }),
  new Response(JSON.stringify({ code: "CONFLICT", message: "Позиция 'Маргарита' закончилась на кухне" }), { status: 409 }),
  new Response("Internal Server Error", { status: 500 }),
];

for (const sample of samples) {
  ApiError.fromResponse(sample).then(error => {
    console.log(error.status, error.code, "→", describeApiError(error));
  });
}