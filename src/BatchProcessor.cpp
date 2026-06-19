/**
 * @file BatchProcessor.cpp
 * @brief Реализация класса BatchProcessor.
 * @date 2026
 */
#include "utils/BatchProcessor.h"
#include "core/FileValidator.h"
#include "utils/AuditLogger.h"
#include <iostream>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <vector>
#include <stdexcept>

namespace fs = std::filesystem;

BatchProcessor::BatchProcessor(SecureDeleter& d, AuditLogger& l)
    : deleter(d), logger(l) {}

std::vector<fs::path> BatchProcessor::collectFiles(const std::string& dir,
                                                   const std::string& extensionFilter,
                                                   long long sizeFilterMin,
                                                   long long sizeFilterMax,
                                                   long long& totalSize) const {
    std::vector<fs::path> files;
    totalSize = 0;
    for (auto& entry : fs::recursive_directory_iterator(dir)) {
        if (!fs::is_regular_file(entry.path())) continue;
        if (!extensionFilter.empty() &&
            entry.path().extension().string() != extensionFilter) continue;
        std::error_code ec;
        auto size = fs::file_size(entry.path(), ec);
        if (ec) continue;
        // Приводим беззнаковый размер к знаковому для сравнения
        long long fileSize = static_cast<long long>(size);
        if (sizeFilterMin >= 0 && fileSize < sizeFilterMin) continue;
        if (sizeFilterMax >= 0 && fileSize > sizeFilterMax) continue;
        files.push_back(entry.path());
        totalSize += fileSize;
    }
    return files;
}

void BatchProcessor::printProgressBar(long long processedSize, long long totalSize,
                                      const fs::path& currentFile,
                                      double elapsedSec) const {
    double percent = (processedSize * 100.0) / totalSize;
    double speedMBps = (processedSize / (1024.0 * 1024.0)) / elapsedSec;
    int barLen = 20;
    int filled = static_cast<int>(percent / 100.0 * barLen);
    std::string bar(filled, '#');
    bar.append(barLen - filled, '.');
    std::cout << "\r[ " << bar << " ] " << std::fixed << std::setprecision(1) << percent << "% | "
              << "Файл: " << currentFile.filename().string() << " | "
              << "Скорость: " << std::setprecision(2) << speedMBps << " МБ/с | "
              << "Время: " << std::setprecision(1) << elapsedSec << " с    " << std::flush;
}

void BatchProcessor::processDirectory(const std::string& dir,
                                      OverwritePattern pattern, int passes,
                                      const std::string& extensionFilter,
                                      long long sizeFilterMin, long long sizeFilterMax) {
    if (!fs::exists(dir) || !fs::is_directory(dir)) {
        throw std::runtime_error("Directory does not exist: " + dir);
    }

    long long totalSize = 0;
    std::vector<fs::path> files = collectFiles(dir, extensionFilter,
                                               sizeFilterMin, sizeFilterMax, totalSize);
    if (files.empty()) {
        std::cout << "Нет файлов, соответствующих критериям, в директории: " << dir << '\n';
        return;
    }

    std::cout << "Найдено файлов: " << files.size()
              << ", общий объём: " << (totalSize / (1024.0 * 1024.0)) << " МБ\n";

    FileValidator validator;
    int processed = 0, success = 0;
    long long processedSize = 0;
    auto startTime = std::chrono::steady_clock::now();

    for (const auto& file : files) {
        ++processed;
        std::error_code ec;
        long long fileSize = static_cast<long long>(fs::file_size(file, ec));
        if (ec) fileSize = 0;

        FileValidationResult valRes = validator.validate(file.string());
        if (valRes != FileValidationResult::OK) {
            DeletionResult failRes;
            failRes.success = false;
            failRes.path = file.string();
            failRes.passes_performed = passes;
            failRes.pattern_used = pattern;
            failRes.error_message = "Validation failed";
            logger.log(failRes);
            processedSize += fileSize;
            continue;
        }

        DeletionResult res = deleter.deleteSecurely(file.string(), pattern, passes);
        if (res.success) ++success;
        logger.log(res);
        processedSize += fileSize;

        double elapsedSec = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - startTime).count();
        printProgressBar(processedSize, totalSize, file, elapsedSec);
    }
    std::cout << "\n\nПакетная обработка завершена. Успешно удалено: "
              << success << " из " << files.size() << '\n';
}