/**
 * @file FileUtils.cpp
 * @brief Реализация утилитных функций для работы с файлами.
 * @date 2026
 */
#include "utils/FileUtils.h"
#include <cstring>
#include <random>

#ifdef __linux__
#include <unistd.h>
#endif

namespace FileUtils {

void flushToDisk(std::fstream& file) {
    file.flush();
#ifdef __linux__
    int fd = fileno(file.rdbuf()->fd());
    if (fd != -1) {
        fsync(fd);
    }
#endif
}

void fillBuffer(char* buffer, size_t size, OverwritePattern pattern, std::mt19937& rng) {
    switch (pattern) {
        case OverwritePattern::ZERO:
            std::memset(buffer, 0x00, size);
            break;
        case OverwritePattern::ONE:
            std::memset(buffer, 0xFF, size);
            break;
        case OverwritePattern::RANDOM:
            {
                std::uniform_int_distribution<unsigned int> dist(0, 255);
                for (size_t i = 0; i < size; ++i) {
                    buffer[i] = static_cast<char>(dist(rng));
                }
            }
            break;
    }
}

} 