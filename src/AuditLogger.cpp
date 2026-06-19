/**
 * @file AuditLogger.cpp
 * @brief Реализация класса AuditLogger.
 * @date 2026
 */
#include "utils/AuditLogger.h"
#include "utils/Config.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <ctime>

AuditLogger::AuditLogger() : fileLoggingEnabled(true) {
    try {
        auto& cfg = Config::getInstance();
        logFilePath = cfg.getLogFile().generic_string();
        std::filesystem::path logDir = cfg.getLogDir();
        if (!std::filesystem::exists(logDir)) {
            std::filesystem::create_directories(logDir);
        }
        if (!std::filesystem::exists(logFilePath)) {
            std::ofstream file(logFilePath);
            if (!file.is_open())
                throw std::runtime_error("Cannot create log file");
            file << "Timestamp,Path,Algorithm,Passes,Status\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "CRITICAL: Failed to initialize logger: " << e.what() << '\n';
        std::cerr << "Logging will be disabled (errors go to stderr).\n";
        fileLoggingEnabled = false;
        logFilePath.clear();
    }
}

std::string AuditLogger::getCurrentTime() const noexcept {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::tm bt;
#ifdef _WIN32
    localtime_s(&bt, &in_time_t);
#else
    localtime_r(&in_time_t, &bt);
#endif
    std::ostringstream oss;
    oss << std::put_time(&bt, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void AuditLogger::log(const DeletionResult& result) noexcept {
    if (fileLoggingEnabled && !logFilePath.empty()) {
        std::ofstream file(logFilePath, std::ios::app);
        if (file.is_open()) {
            file << getCurrentTime() << ","
                 << result.path << ","
                 << patternToString(result.pattern_used) << ","
                 << result.passes_performed << ","
                 << (result.success ? "SUCCESS" : "ERROR") << '\n';
            if (!file.good()) {
                std::cerr << "Logger warning: write failed. Disabling file logging.\n";
                fileLoggingEnabled = false;
            } else {
                return;
            }
        } else {
            fileLoggingEnabled = false;
        }
    }

    std::cerr << "LOG (stderr): " << getCurrentTime() << " | "
              << result.path << " | "
              << patternToString(result.pattern_used) << " | "
              << result.passes_performed << " | "
              << (result.success ? "SUCCESS" : "ERROR") << '\n';
}

void AuditLogger::log(const std::string& message) noexcept {
    if (fileLoggingEnabled && !logFilePath.empty()) {
        std::ofstream file(logFilePath, std::ios::app);
        if (file.is_open()) {
            file << getCurrentTime() << ",INFO,,\"" << message << "\"\n";
            if (!file.good()) {
                std::cerr << "Logger warning: write failed. Disabling file logging.\n";
                fileLoggingEnabled = false;
            } else {
                return;
            }
        } else {
            fileLoggingEnabled = false;
        }
    }
    std::cerr << "LOG (stderr): " << getCurrentTime() << " | INFO | " << message << '\n';
}

void AuditLogger::showLog() const noexcept {
    if (!fileLoggingEnabled || logFilePath.empty()) {
        std::cout << "Файловое логирование отключено (нет доступа к лог-файлу).\n";
        return;
    }
    std::ifstream file(logFilePath);
    if (!file.is_open()) {
        std::cout << "Не удалось открыть лог-файл: " << logFilePath << '\n';
        return;
    }
    std::cout << "\n=== Содержимое лога (" << logFilePath << ") ===\n";
    std::string line;
    while (std::getline(file, line))
        std::cout << line << '\n';
    std::cout << "========================================\n";
}