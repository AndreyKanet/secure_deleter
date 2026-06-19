/**
 * @file AuditLogger.h
 * @brief Класс для ведения аудита операций (логирование в CSV-файл и на stderr).
 * @date 2026
 */

#ifndef AUDITLOGGER_H
#define AUDITLOGGER_H

#include <string>
#include "utils/common.h"

/**
 * @brief Аудиторский логгер.
 * 
 * Записывает результаты удаления и информационные сообщения в CSV-файл,
 * а при недоступности файла — дублирует вывод в stderr.
 */
class AuditLogger {
public:
    /**
     * @brief Конструктор. Инициализирует логгер, создаёт директорию и файл, если необходимо.
     */
    AuditLogger();

    /**
     * @brief Записать результат удаления в лог.
     * @param result Структура DeletionResult.
     * 
     * Формат CSV: время, путь, паттерн, количество проходов, статус (SUCCESS/ERROR).
     */
    void log(const DeletionResult& result) noexcept;

    /**
     * @brief Записать информационное сообщение в лог.
     * @param message Текст сообщения.
     * 
     * В CSV записывается как: время, INFO, , "сообщение".
     */
    void log(const std::string& message) noexcept;

    /**
     * @brief Вывести содержимое лог-файла в стандартный вывод.
     */
    void showLog() const noexcept;

private:
    std::string logFilePath;          /**< Полный путь к файлу лога. */
    bool fileLoggingEnabled;          /**< Флаг доступности файлового лога. */

    /**
     * @brief Получить текущее время в формате "YYYY-MM-DD HH:MM:SS".
     * @return Строка с текущим временем.
     */
    std::string getCurrentTime() const noexcept;
};

#endif