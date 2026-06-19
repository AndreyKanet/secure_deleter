/**
 * @file BatchProcessor.h
 * @brief Класс для пакетной обработки файлов в директории.
 * @date 2026
 */

#ifndef BATCHPROCESSOR_H
#define BATCHPROCESSOR_H

#include <string>
#include <vector>
#include <filesystem>
#include "core/SecureDeleter.h"
#include "utils/AuditLogger.h"

/**
 * @brief Обработчик пакетного удаления файлов.
 * 
 * Собирает файлы из директории по фильтрам, запускает безопасное удаление
 * для каждого, отображает прогресс-бар и логирует результаты.
 */
class BatchProcessor {
public:
    /**
     * @brief Конструктор.
     * @param deleter Ссылка на объект SecureDeleter.
     * @param logger  Ссылка на объект AuditLogger.
     */
    BatchProcessor(SecureDeleter& deleter, AuditLogger& logger);

    /**
     * @brief Обработать все файлы в директории, соответствующие фильтрам.
     * @param dir            Путь к директории.
     * @param pattern        Паттерн перезаписи.
     * @param passes         Количество проходов.
     * @param extensionFilter Фильтр по расширению (например ".txt"). Пустая строка — все файлы.
     * @param sizeFilterMin  Минимальный размер в байтах (-1 — без ограничений).
     * @param sizeFilterMax  Максимальный размер в байтах (-1 — без ограничений).
     * @throw std::runtime_error Если директория не существует или не является директорией.
     */
    void processDirectory(const std::string& dir,
                          OverwritePattern pattern, int passes,
                          const std::string& extensionFilter = "",
                          long long sizeFilterMin = -1, long long sizeFilterMax = -1);

    /**
     * @brief Собрать список файлов в директории с учётом фильтров.
     * @param dir            Путь к директории.
     * @param extensionFilter Фильтр по расширению.
     * @param sizeFilterMin  Минимальный размер.
     * @param sizeFilterMax  Максимальный размер.
     * @param totalSize      [out] Суммарный размер всех собранных файлов.
     * @return Вектор путей к файлам.
     */
    std::vector<std::filesystem::path> collectFiles(const std::string& dir,
                                                    const std::string& extensionFilter,
                                                    long long sizeFilterMin,
                                                    long long sizeFilterMax,
                                                    long long& totalSize) const;

private:
    SecureDeleter& deleter; /**< Ссылка на объект удаления. */
    AuditLogger& logger;    /**< Ссылка на логгер. */

    /**
     * @brief Вывести прогресс-бар в консоль.
     * @param processedSize Обработанный объём данных.
     * @param totalSize     Общий объём.
     * @param currentFile   Текущий обрабатываемый файл.
     * @param elapsedSec    Прошедшее время в секундах.
     */
    void printProgressBar(long long processedSize, long long totalSize,
                          const std::filesystem::path& currentFile,
                          double elapsedSec) const;
};

#endif