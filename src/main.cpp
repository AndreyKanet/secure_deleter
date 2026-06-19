/**
 * @file main.cpp
 * @brief Точка входа в программу. Интерактивное консольное меню.
 * @date 2026
 */
#include <iostream>
#include <string>
#include <limits>
#include <filesystem>
#include <stdexcept>
#include "core/FileValidator.h"
#include "core/SecureDeleter.h"
#include "utils/AuditLogger.h"
#include "utils/BatchProcessor.h"
#include "utils/Config.h"

namespace {
    OverwritePattern choosePattern() {
        int choice;
        std::cout << "Выберите алгоритм перезаписи:\n";
        std::cout << "1. Нули (0x00)\n";
        std::cout << "2. Единицы (0xFF)\n";
        std::cout << "3. Случайные байты\n";
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        switch (choice) {
            case 1: return OverwritePattern::ZERO;
            case 2: return OverwritePattern::ONE;
            default: return OverwritePattern::RANDOM;
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        Config::getInstance().parseCommandLine(argc, argv);
        FileValidator validator;
        SecureDeleter deleter;
        AuditLogger logger;
        BatchProcessor batchProcessor(deleter, logger);

        int choice;
        std::string path;

        while (true) {
            std::cout << "\n=== Утилита безопасного удаления файлов ===\n";
            std::cout << "1. Проверить файл (валидация)\n";
            std::cout << "2. Перезаписать файл (с выбором паттерна и проходов)\n";
            std::cout << "3. Безопасно удалить файл (перезапись + верификация + удаление)\n";
            std::cout << "4. Пакетная обработка директории\n";
            std::cout << "5. Просмотреть лог\n";
            std::cout << "6. Выход\n";
            std::cout << "Выберите опцию: ";

            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка: введите число от 1 до 6.\n";
                continue;
            }

            try {
                switch (choice) {
                    case 1:
                        std::cout << "Введите путь к файлу: ";
                        std::cin >> path;
                        {
                            FileValidationResult st = validator.validate(path);
                            std::string statusStr;
                            switch (st) {
                                case FileValidationResult::OK:
                                    statusStr = "ДОПУСТИМ (можно удалять)";
                                    break;
                                case FileValidationResult::SKIP:
                                    statusStr = "ПРОПУЩЕН (не подходит)";
                                    break;
                                case FileValidationResult::ERR:
                                    statusStr = "ОШИБКА";
                                    break;
                            }
                            std::cout << "Результат проверки: " << statusStr << '\n';
                            logger.log("Проверка файла " + path + " = " + statusStr);
                        }
                        break;
                    case 2:
                        std::cout << "Введите путь к файлу: ";
                        std::cin >> path;
                        if (validator.validate(path) != FileValidationResult::OK) {
                            std::cout << "Нельзя перезаписать: проверка не пройдена.\n";
                            break;
                        }
                        {
                            OverwritePattern pattern = choosePattern();
                            int passes;
                            std::cout << "Количество проходов (1-10, по умолчанию 1): ";
                            std::cin >> passes;
                            if (passes < 1) passes = DEFAULT_PASSES;
                            if (passes > MAX_PASSES) passes = MAX_PASSES;
                            if (deleter.overwrite(path, pattern, passes)) {
                                std::cout << "Перезапись выполнена успешно.\n";
                                DeletionResult tmp;
                                tmp.success = true;
                                tmp.path = path;
                                tmp.passes_performed = passes;
                                tmp.pattern_used = pattern;
                                logger.log(tmp);
                            }
                        }
                        break;
                    case 3:
                        std::cout << "Введите путь к файлу: ";
                        std::cin >> path;
                        if (validator.validate(path) != FileValidationResult::OK) {
                            std::cout << "Нельзя безопасно удалить: проверка не пройдена.\n";
                            break;
                        }
                        {
                            OverwritePattern pattern = choosePattern();
                            int passes;
                            std::cout << "Количество проходов (1-10, по умолчанию 1): ";
                            std::cin >> passes;
                            if (passes < 1) passes = DEFAULT_PASSES;
                            if (passes > MAX_PASSES) passes = MAX_PASSES;
                            DeletionResult res = deleter.deleteSecurely(path, pattern, passes);
                            logger.log(res);
                            if (res.success)
                                std::cout << "Файл безопасно удалён.\n";
                            else
                                std::cout << "Не удалось безопасно удалить файл: "
                                          << res.error_message << '\n';
                        }
                        break;
                    case 4:
                        std::cout << "Введите путь к директории: ";
                        std::cin >> path;
                        {
                            OverwritePattern pattern = choosePattern();
                            int passes;
                            std::cout << "Количество проходов (1-10, по умолчанию 1): ";
                            std::cin >> passes;
                            if (passes < 1) passes = DEFAULT_PASSES;
                            if (passes > MAX_PASSES) passes = MAX_PASSES;

                            std::string extFilter;
                            std::cout << "Фильтр по расширению (например .txt, оставьте пустым): ";
                            std::cin >> extFilter;
                            if (!extFilter.empty() && extFilter[0] != '.')
                                extFilter = "." + extFilter;

                            long long minSize = -1, maxSize = -1;
                            std::cout << "Минимальный размер (байт, отрицательное - без ограничений): ";
                            std::cin >> minSize;
                            std::cout << "Максимальный размер (байт, отрицательное - без ограничений): ";
                            std::cin >> maxSize;
                            if (minSize < 0) minSize = -1;
                            if (maxSize < 0) maxSize = -1;

                            batchProcessor.processDirectory(path, pattern, passes,
                                                            extFilter, minSize, maxSize);
                        }
                        break;
                    case 5:
                        logger.showLog();
                        break;
                    case 6:
                        std::cout << "Выход из программы.\n";
                        return 0;
                    default:
                        std::cout << "Неверный выбор. Введите число от 1 до 6.\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "Ошибка: " << e.what() << '\n';
                try {
                    logger.log("Критическая ошибка: " + std::string(e.what()));
                } catch (...) {}
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Не удалось инициализировать программу: " << e.what() << '\n';
        return 1;
    }
    return 0;
}