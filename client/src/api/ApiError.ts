/*
  Собственный класс ошибок

  ApiError это ошибка, которая кроме текста хранит HTTP-статус и код ошибки сервера, 
  чтобы клиент мог решать, как реагировать
*/

// Тело ответа с ошибкой: поля необязательные, потому что сервер может прислать не JSON
type ErrorBody = { code?: string; message?: string };

export class ApiError extends Error {
  // HTTP-статус (400, 404, 409, 500)
  readonly status: number;
  // Код ошибки сервера (VALIDATION, NOT_FOUND, CONFLICT, INTERNAL)
  readonly code: string;

  constructor(status: number, code: string, message: string) {
    super(message);
    this.name = "ApiError";
    this.status = status;
    this.code = code;
  }

  // Читает тело ответа и создаёт ошибку, чтобы компонентам не разбирать JSON самим
  static async fromResponse(response: Response): Promise<ApiError> {
    const body: ErrorBody | null = await response.json().catch(() => null);
    return new ApiError(
      response.status,
      body?.code ?? "UNKNOWN",
      body?.message ?? `HTTP ${response.status}`,
    );
  }
}