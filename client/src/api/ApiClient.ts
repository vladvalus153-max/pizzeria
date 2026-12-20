/* 
    ApiClient это посредник между приложением и источником данных. 
    Он по адресу запрашивет данные и возвращает их в виде объекта нужного типа. 
    Весь код, который знает, откуда и как брать данные, собран в этом классе.
*/

import { ApiError } from "./ApiError";

export class ApiClient {
  // значение задаётся один раз в конструкторе и больше не меняется
  readonly #baseUrl: string;

  constructor(baseUrl: string) {
    // убирает слеш в конце адреса, чтобы не получилось двух слешей подряд
    this.#baseUrl = baseUrl.replace(/\/$/, "");
  }

  /*
    Метод get отправляет запрос по указанному пути, ждёт ответа, проверяет, что код успешный, 
    иначе бросает ошибку, разбирает JSON и возвращает данные нужного типа
  */
  async get<T>(path: string, signal?: AbortSignal): Promise<T> {
    // fetch отправляет запрос. await ждёт ответ, не замораживая страницу
    const response = await fetch(`${this.#baseUrl}${path}`, { signal });

    // Если код не из 200–299
    if (!response.ok) {
      // Вместо обычной Error бросаем ApiError
      throw await ApiError.fromResponse(response);
    }
    
    // json() не знает тип данных, поэтому результат присваиваем переменной нужного типа
    const data: T = await response.json();
    return data;
  }
}

// Один экземпляр на всё приложение
export const api = new ApiClient("/");