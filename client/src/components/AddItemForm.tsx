import { useState } from "react";
import type { FormEvent } from "react";
import type { ItemType, MenuItem } from "../types";

// Объект формы (все поля хранятся строками)
type Draft = {
  type: ItemType;
  id: string;
  name: string;
  price: string;
  available: string;
  sizeCm: string;
  volumeMl: string;
  weightGrams: string;
};

// Объект ошибок (ошибки хранятся по именам полей)
type DraftErrors = Partial<Record<keyof Draft, string>>;

// Пустая форма (начальные значения)
const emptyDraft: Draft = {
  type: "pizza",
  id: "",
  name: "",
  price: "",
  available: "1",
  sizeCm: "30",
  volumeMl: "",
  weightGrams: "",
};

// Проверка значений формы (возвращает объект ошибок)
function validate(draft: Draft, existingIds: string[]): DraftErrors {
  const next: DraftErrors = {};
  const price = Number(draft.price);
  const available = Number(draft.available);
  const sizeCm = Number(draft.sizeCm);
  const volumeMl = Number(draft.volumeMl);
  const weightGrams = Number(draft.weightGrams);

  if (!draft.id.trim()) next.id = "Артикул (ID) не задан";
  else if (existingIds.includes(draft.id.trim())) next.id = "Позиция с таким ID уже существует";

  if (!draft.name.trim()) next.name = "Название позиции не задано";
  if (!(price > 0)) next.price = "Цена должна быть больше 0";
  if (draft.available.trim() === "" || !Number.isInteger(available) || available < 0)
    next.available = "Количество должно быть целым числом, не меньше 0";

  if (draft.type === "pizza" && ![25, 30, 35].includes(sizeCm))
    next.sizeCm = "Диаметр пиццы должен быть 25, 30 или 35 см";
  if (draft.type === "drink" && !(Number.isInteger(volumeMl) && volumeMl > 0))
    next.volumeMl = "Объём напитка должен быть больше 0 мл";
  if (draft.type === "snack" && !(Number.isInteger(weightGrams) && weightGrams > 0))
    next.weightGrams = "Вес закуски должен быть больше 0 г";

  return next;
}

// Сборка готовой позиции (превращает форму в готовый MenuItem)
function buildItem(draft: Draft): MenuItem {
  const common = {
    id: draft.id.trim(),
    name: draft.name.trim(),
    price: Number(draft.price),
    available: Number(draft.available),
  };
  switch (draft.type) {
    case "pizza":
      return { type: "pizza", ...common, sizeCm: Number(draft.sizeCm) };
    case "drink":
      return { type: "drink", ...common, volumeMl: Number(draft.volumeMl) };
    case "snack":
      return { type: "snack", ...common, weightGrams: Number(draft.weightGrams) };
  }
}

// Описывает, какие входные данные (пропсы) принимает компонент
// массив существующих ID и колбэк-функцию, которая вызывается с готовым MenuItem, когда пользователь добавляет позицию.
type AddItemFormProps = {
  existingIds: string[];
  onAdd: (item: MenuItem) => void;
};


export function AddItemForm({ existingIds, onAdd }: AddItemFormProps) {
  // хук текущего значения полей (тип Draft, начальное значение emptyDraft)
  const [form, setForm] = useState<Draft>(emptyDraft);
  // хук текущих ошибок (тип DraftErrors, начальное значение {}).
  const [errors, setErrors] = useState<DraftErrors>({});

  // Ввод в поле (изменение поля)
  function handleChange(field: keyof Draft, value: string) {
    setForm({ ...form, [field]: value });
  }

  // Отправка
  function handleSubmit(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    const found = validate(form, existingIds);
    setErrors(found);
    // Если есть хотя бы одна ошибка, позицию не добавляем
    if (Object.keys(found).length > 0) return;
    onAdd(buildItem(form));
    setForm(emptyDraft);
  }

  return (
    // JSX-разметка формы добавления позиции
    <form className="form" noValidate onSubmit={handleSubmit}>
      <h2>Добавить позицию</h2>

      <label>
        Вид
        <select value={form.type} onChange={event => handleChange("type", event.target.value)}>
          <option value="pizza">Пицца</option>
          <option value="drink">Напиток</option>
          <option value="snack">Закуска</option>
        </select>
      </label>

      <label>
        Код
        <input value={form.id} onChange={event => handleChange("id", event.target.value)} />
      </label>
      {errors.id && <p className="error">{errors.id}</p>}

      <label>
        Название
        <input value={form.name} onChange={event => handleChange("name", event.target.value)} />
      </label>
      {errors.name && <p className="error">{errors.name}</p>}

      <label>
        Цена, BYN
        <input
          type="number"
          value={form.price}
          onChange={event => handleChange("price", event.target.value)}
        />
      </label>
      {errors.price && <p className="error">{errors.price}</p>}

      <label>
        Доступно, шт.
        <input
          type="number"
          value={form.available}
          onChange={event => handleChange("available", event.target.value)}
        />
      </label>
      {errors.available && <p className="error">{errors.available}</p>}

      {form.type === "pizza" && (
        <label>
          Диаметр, см
          <select value={form.sizeCm} onChange={event => handleChange("sizeCm", event.target.value)}>
            <option value="25">25</option>
            <option value="30">30</option>
            <option value="35">35</option>
          </select>
        </label>
      )}
      {form.type === "pizza" && errors.sizeCm && <p className="error">{errors.sizeCm}</p>}

      {form.type === "drink" && (
        <label>
          Объём, мл
          <input
            type="number"
            value={form.volumeMl}
            onChange={event => handleChange("volumeMl", event.target.value)}
          />
        </label>
      )}
      {form.type === "drink" && errors.volumeMl && <p className="error">{errors.volumeMl}</p>}

      {form.type === "snack" && (
        <label>
          Вес, г
          <input
            type="number"
            value={form.weightGrams}
            onChange={event => handleChange("weightGrams", event.target.value)}
          />
        </label>
      )}
      {form.type === "snack" && errors.weightGrams && <p className="error">{errors.weightGrams}</p>}

      <button type="submit">Добавить</button>
    </form>
  );
}