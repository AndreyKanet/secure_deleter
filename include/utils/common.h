/**
 * @file common.h
 * @brief Общие константы, перечисления и структуры, используемые во всём проекте.
 * @date 2026
 */

#ifndef SECURE_DELETER_COMMON_H
#define SECURE_DELETER_COMMON_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

/**
 * @brief Размер буфера для операций чтения/записи (64 КБ).
 */
constexpr size_t DEFAULT_BUFFER_SIZE = 64 * 1024;

/**
 * @brief Количество проходов перезаписи по умолчанию.
 */
constexpr int DEFAULT_PASSES = 1;

/**
 * @brief Максимально допустимое количество проходов перезаписи.
 */
constexpr int MAX_PASSES = 10;

/**
 * @brief Тип паттерна (шаблона) для перезаписи данных.
 */
enum class OverwritePattern : uint8_t {
    ZERO,   /**< Заполнение нулевыми байтами (0x00). */
    ONE,    /**< Заполнение единичными байтами (0xFF). */
    RANDOM  /**< Заполнение случайными байтами. */
};

/**
 * @brief Результат проверки файла на возможность безопасного удаления.
 */
enum class FileValidationResult {
    OK,    /**< Файл пригоден для удаления. */
    SKIP,  /**< Файл не подходит (пропускается). */
    ERR    /**< Произошла ошибка при проверке. */
};

/**
 * @brief Статус выполнения операции удаления.
 */
enum class OperationStatus {
    SUCCESS, /**< Операция выполнена успешно. */
    ERR      /**< Произошла ошибка. */
};

/**
 * @brief Структура, хранящая результат операции безопасного удаления.
 */
struct DeletionResult {
    bool success;                      /**< Флаг успешности операции. */
    std::string path;                  /**< Путь к файлу. */
    std::string error_message;         /**< Сообщение об ошибке (если есть). */
    OperationStatus status;            /**< Статус выполнения. */
    int passes_performed;              /**< Фактическое количество выполненных проходов. */
    OverwritePattern pattern_used;     /**< Использованный паттерн перезаписи. */
};

/**
 * @brief Преобразует значение перечисления OverwritePattern в строковое представление.
 * @param p Паттерн перезаписи.
 * @return Строковое представление (ZERO, ONE, RANDOM или UNKNOWN).
 */
constexpr std::string_view patternToString(OverwritePattern p) noexcept {
    switch (p) {
        case OverwritePattern::ZERO:   return "ZERO";
        case OverwritePattern::ONE:    return "ONE";
        case OverwritePattern::RANDOM: return "RANDOM";
        default:                       return "UNKNOWN";
    }
}

#endif