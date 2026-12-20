/*
  Класс-предохранитель: если при отрисовке вложенных в него компонентов случилась ошибка, 
  он показывает запасной экран с кнопкой перезагрузки, а не оставляет страницу пустой
*/

import * as React from "react";

type Props = { children: React.ReactNode };
type State = { hasError: boolean };

// Перехватывает ошибки отрисовки дочерних компонентов
export class ErrorBoundary extends React.Component<Props, State> {
  // Начальное состояние: ошибки нет
  state: State = { hasError: false };

  // В одном из вложенных компонентов при отрисовке произошла ошибка
  static getDerivedStateFromError(): State {
    return { hasError: true };
  }

  // Ошибка перехвачена
  componentDidCatch(error: Error) {
    console.error("Ошибка рендера:", error);
  }

  // Отрисовка запасного экрана 
  render() {
    if (this.state.hasError) {
      return (
        <div className="error">
          <p>Раздел не удалось отобразить.</p>
          <button onClick={() => location.reload()}>Перезагрузить</button>
        </div>
      );
    }
    return this.props.children;
  }
}