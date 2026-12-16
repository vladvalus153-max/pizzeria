/*
  useFetch - это универсальный хук, который по адресу загружает данные нужного 
  типа и возвращает их вместе со статусом загрузки и текстом ошибки
*/
import { useEffect, useState } from "react";
import { api } from "../api/ApiClient";

// Cвой хук: функция, которая внутри вызывает другие хуки.
export function useFetch<T>(path: string) {
  // Три состояния экрана: данные, загрузка и ошибка
  const [data, setData] = useState<T | null>(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    const controller = new AbortController();
    setLoading(true);
    setError(null);

    api.get<T>(path, controller.signal)
      .then(result => {
        setData(result);
        setLoading(false);
      })
      .catch((e: unknown) => {
        // Отмена запроса при закрытии страницы это не ошибка
        if (controller.signal.aborted) return;
        setError(e instanceof Error ? e.message : "Ошибка загрузки");
        setLoading(false);
      });

    return () => controller.abort();
  }, [path]);

  // Хук возвращает объект из трёх значений
  return { data, loading, error };
}