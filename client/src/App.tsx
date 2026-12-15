import { useEffect, useState } from "react";
import { api } from "./api/ApiClient";
import { AddItemForm } from "./components/AddItemForm";
import { MenuItemCard } from "./components/MenuItemCard";
import type { MenuItem } from "./types";

export default function App() {
  // Три состояния экрана: данные, загрузка и ошибка
  const [items, setItems] = useState<MenuItem[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState("");

  // Загрузка каталога один раз при первом показе
  useEffect(() => {
    // AbortController - пульт отмены запроса. 
    // Его signal передаём в fetch, а controller.abort() отменяет запрос
    const controller = new AbortController();

    api.get<MenuItem[]>("/items.json", controller.signal)
      .then(result => {
        setItems(result);
        setLoading(false);
      })
      .catch((e: unknown) => {
        // Если запрос отменён при закрытии страницы, это не ошибка
        if (controller.signal.aborted) return;
        setError(e instanceof Error ? e.message : "Неизвестная ошибка");
        setLoading(false);
      });

    // Отменяем запрос, если компонент убрали с экрана
    return () => controller.abort();
  }, []);

  function handleAdd(newItem: MenuItem) {
    setItems([...items, newItem]);
  }

  // три состояния экрана: Загрузка, Ошибка, Каталог позиций
  if (loading) return <p>Загрузка…</p>;
  if (error) return <p>Ошибка: {error}</p>;

  return (
    <>
      <AddItemForm existingIds={items.map(item => item.id)} onAdd={handleAdd} />
      {items.length === 0 ? (
        <p>Каталог пуст</p>
      ) : (
        <main className="catalog">
          {items.map(item => <MenuItemCard key={item.id} item={item} />)}
        </main>
      )}
    </>
  );
}