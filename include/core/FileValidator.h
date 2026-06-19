/**
 * @file FileValidator.h
 * @brief Класс для проверки файла перед безопасным удалением.
 * @date 2026
 */

#ifndef FILEVALIDATOR_H
#define FILEVALIDATOR_H

#include <string>
#include "utils/common.h"

/**
 * @brief Валидатор файлов.
 * 
 * Проверяет существование, тип (обычный файл), права на запись,
 * скрытость/системность, а также возможность монопольного доступа (блокировка).
 */
class FileValidator {
public:
    /**
     * @brief Проверить файл по указанному пути.
     * @param path Путь к файлу.
     * @return Результат проверки (OK, SKIP, ERR).
     * 
     * @retval OK    Файл пригоден для удаления.
     * @retval SKIP  Файл не подходит (например, скрытый, заблокирован, не регулярный).
     * @retval ERR   Произошла ошибка (например, файл не существует).
     */
    [[nodiscard]] FileValidationResult validate(const std::string& path) const;
};

#endif