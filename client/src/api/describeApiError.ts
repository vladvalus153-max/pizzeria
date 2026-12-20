/*
  Превращает ApiError в готовое сообщение для пользователя, 
  выбирая формулировку по HTTP-статусу.
*/

import type { ApiError } from "./ApiError";

// Разные сообщения для разных статусов. Текст берётся из ответа сервера
export function describeApiError(error: ApiError): string {
  if (error.status === 400) return `Некорректные данные: ${error.message}`;
  if (error.status === 404) return `Запись не найдена: ${error.message}`;
  if (error.status === 409) return `Конфликт: ${error.message}`;
  return "Сервер недоступен, попробуйте позже";
}