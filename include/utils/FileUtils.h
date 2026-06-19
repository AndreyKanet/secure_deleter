/**
 * @file FileUtils.h
 * @brief Набор утилитных функций для работы с файлами (запись, синхронизация).
 * @date 2026
 */

#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <fstream>
#include <cstddef>
#include <random>
#include "utils/common.h"

/**
 * @brief Пространство имён для вспомогательных файловых операций.
 */
namespace FileUtils {

    /**
     * @brief Сбросить буфер потока на диск и выполнить синхронизацию (fsync на Linux).
     * @param file Ссылка на объект std::fstream.
     */
    void flushToDisk(std::fstream& file);

    /**  
     * @brief Заполнить буфер данными в соответствии с заданным паттерном.
     * @param buffer  Указатель на буфер.
     * @param size    Размер буфера в байтах.
     * @param pattern Паттерн заполнения (ZERO, ONE, RANDOM).
     * @param rng     Генератор случайных чисел (используется только для RANDOM).
     */
    void fillBuffer(char* buffer, size_t size, OverwritePattern pattern, std::mt19937& rng);

}

#endif