import { useEffect, useState } from "react";
import { api } from "../api/ApiClient";
import { ApiError } from "../api/ApiError";
import { describeApiError } from "../api/describeApiError";

// Загрузка данных: тип данных T указывается при вызыве
export function useFetch<T>(path: string) {
  const [data, setData] = useState<T | null>(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);
  // Счётчик попыток: при увеличении эффект запускается заново
  const [attempt, setAttempt] = useState(0);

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
        if (e instanceof ApiError) {
          setError(describeApiError(e));
        } else {
          setError(e instanceof Error ? e.message : "Ошибка загрузки");
        }
        setLoading(false);
      });

    return () => controller.abort();
  }, [path, attempt]);

  function reload() {
    setAttempt(attempt + 1);
  }

  return { data, loading, error, reload };
}