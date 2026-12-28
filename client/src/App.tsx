import { useMemo, useState } from "react";
import { AddItemForm } from "./components/AddItemForm";
import { ErrorBoundary } from "./components/ErrorBoundary";
import { MenuItemCard } from "./components/MenuItemCard";
import { useFetch } from "./hooks/useFetch";
import type { MenuItem } from "./types";

export default function App() {
  // Позиции приходят с сервера по сети (через прокси Vite)
  const { data, loading, error, reload } = useFetch<MenuItem[]>("/api/menu");
  // Состояние для позиций добавленных через форму
  const [added, setAdded] = useState<MenuItem[]>([]);
  // Состояние поиска
  const [search, setSearch] = useState("");

  // Все позиции: загруженные и добавленные
  const items = useMemo(() => [...(data ?? []), ...added], [data, added]);

  // Поиск по части названия и сортировка по цене
  const visible = useMemo(() => {
    const query = search.trim().toLowerCase();
    return items
      .filter(item => item.name.toLowerCase().includes(query))
      .sort((a, b) => a.price - b.price || a.id.localeCompare(b.id));
  }, [items, search]);

  // Добавление через форму
  function handleAdd(newItem: MenuItem) {
    setAdded([...added, newItem]);
  }

  // Что показать вместо каталога: пусто, ничего не найдено или сами карточки
  function renderCatalog() {
    if (items.length === 0) return <p>Каталог пуст</p>;
    if (visible.length === 0) return <p>Ничего не найдено</p>;
    return (
      <main className="catalog">
        {visible.map(item => <MenuItemCard key={item.id} item={item} />)}
      </main>
    );
  }

  // Три состояния экрана: Загрузка, Ошибка, Каталог позиций с формой и поиском
  if (loading) return <p>Загрузка…</p>;
  if (error) {
    return (
      <div className="error">
        <p>Ошибка: {error}</p>
        <button onClick={reload}>Повторить</button>
      </div>
    );
  }

  return (
    <>
      <ErrorBoundary>
        <AddItemForm existingIds={items.map(item => item.id)} onAdd={handleAdd} />
      </ErrorBoundary>

      <label>
        Поиск по названию
        <input value={search} onChange={event => setSearch(event.target.value)} />
      </label>

      <ErrorBoundary>
        {renderCatalog()}
      </ErrorBoundary>
    </>
  );
}