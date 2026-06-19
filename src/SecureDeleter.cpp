/**
 * @file SecureDeleter.cpp
 * @brief Реализация класса SecureDeleter.
 * @date 2026
 */
#include "core/SecureDeleter.h"
#include "utils/FileUtils.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <random>
#include <stdexcept>

namespace fs = std::filesystem;

void SecureDeleter::writeSinglePass(std::fstream& file, std::streamsize fileSize,
                                    OverwritePattern pattern, int passNumber,
                                    const std::string& path) {
    const size_t bufferSize = DEFAULT_BUFFER_SIZE;
    std::vector<char> buffer(bufferSize);
    std::mt19937 rng(12345);

    file.seekp(0, std::ios::beg);
    if (file.fail()) {
        throw std::runtime_error("Seek error in pass " + std::to_string(passNumber) + ": " + path);
    }

    std::streamsize totalWritten = 0;
    while (totalWritten < fileSize) {
        std::streamsize toWrite = std::min(bufferSize, static_cast<size_t>(fileSize - totalWritten));
        FileUtils::fillBuffer(buffer.data(), toWrite, pattern, rng);
        file.write(buffer.data(), toWrite);
        if (file.fail()) {
            throw std::runtime_error("Write error in pass " + std::to_string(passNumber) + ": " + path);
        }
        totalWritten += toWrite;
    }
    FileUtils::flushToDisk(file);
    if (file.fail()) {
        throw std::runtime_error("Flush error after pass " + std::to_string(passNumber) + ": " + path);
    }
}

bool SecureDeleter::overwrite(const std::string& pathStr, OverwritePattern pattern, int passes) {
    if (passes <= 0) passes = DEFAULT_PASSES;
    if (passes > MAX_PASSES) passes = MAX_PASSES;

    fs::path path(pathStr);
    std::fstream file(path, std::ios::binary | std::ios::in | std::ios::out);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for overwrite: " + pathStr);
    }

    file.seekg(0, std::ios::end);
    std::streamsize fileSize = file.tellg();
    if (fileSize <= 0) {
        file.close();
        throw std::runtime_error("File empty or cannot determine size: " + pathStr);
    }
    file.seekg(0, std::ios::beg);

    for (int pass = 0; pass < passes; ++pass) {
        writeSinglePass(file, fileSize, pattern, pass + 1, pathStr);
    }

    file.close();
    std::cout << "Перезапись выполнена: " << passes << " проход(ов) "
              << patternToString(pattern) << " для " << pathStr << '\n';
    return true;
}

bool SecureDeleter::verify(const std::string& pathStr, OverwritePattern pattern) const {
    fs::path path(pathStr);
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for verification: " + pathStr);
    }

    file.seekg(0, std::ios::end);
    std::streamsize fileSize = file.tellg();
    if (fileSize <= 0) {
        file.close();
        throw std::runtime_error("File empty for verification: " + pathStr);
    }
    file.seekg(0, std::ios::beg);

    const size_t bufferSize = DEFAULT_BUFFER_SIZE;
    std::vector<char> readBuffer(bufferSize);
    std::vector<char> expectedBuffer(bufferSize);
    std::mt19937 rng(12345);

    std::streamsize totalRead = 0;
    while (totalRead < fileSize) {
        std::streamsize toRead = std::min(bufferSize, static_cast<size_t>(fileSize - totalRead));
        file.read(readBuffer.data(), toRead);
        if (file.fail()) {
            file.close();
            throw std::runtime_error("Read error during verification: " + pathStr);
        }
        FileUtils::fillBuffer(expectedBuffer.data(), toRead, pattern, rng);
        if (std::memcmp(readBuffer.data(), expectedBuffer.data(), toRead) != 0) {
            file.close();
            throw std::runtime_error("Verification failed at offset " + std::to_string(totalRead));
        }
        totalRead += toRead;
    }
    file.close();
    std::cout << "Верификация успешна для " << pathStr << '\n';
    return true;
}

DeletionResult SecureDeleter::deleteSecurely(const std::string& path, OverwritePattern pattern, int passes) {
    DeletionResult result;
    result.path = path;
    result.passes_performed = (passes <= 0) ? DEFAULT_PASSES : (passes > MAX_PASSES ? MAX_PASSES : passes);
    result.pattern_used = pattern;

    try {
        overwrite(path, pattern, passes);
        verify(path, pattern);

        if (std::remove(path.c_str()) != 0) {
            throw std::runtime_error("std::remove failed for " + path);
        }
        if (fs::exists(path)) {
            throw std::runtime_error("File still exists after deletion: " + path);
        }

        result.success = true;
        result.status = OperationStatus::SUCCESS;
        std::cout << "Файл успешно безопасно удалён: " << path << '\n';
    } catch (const std::exception& e) {
        result.success = false;
        result.status = OperationStatus::ERR;
        result.error_message = e.what();
    }
    return result;
}