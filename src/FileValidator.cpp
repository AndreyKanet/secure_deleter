/**
 * @file FileValidator.cpp
 * @brief Реализация класса FileValidator.
 * @date 2026
 */
#include "core/FileValidator.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <system_error>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/file.h>
#include <unistd.h>
#include <fcntl.h>
#endif

namespace fs = std::filesystem;

namespace {
    bool isHiddenOrSystem(const fs::path& path) noexcept {
#ifdef _WIN32
        DWORD attrs = GetFileAttributesW(path.wstring().c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) return false;
        return (attrs & FILE_ATTRIBUTE_HIDDEN) || (attrs & FILE_ATTRIBUTE_SYSTEM);
#else
        std::string filename = path.filename().string();
        return !filename.empty() && filename[0] == '.';
#endif
    }

    bool hasWritePermission(const fs::path& path) noexcept {
#ifdef _WIN32

        DWORD attrs = GetFileAttributesW(path.wstring().c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) return false;
        if (attrs & FILE_ATTRIBUTE_READONLY) return false;


        HANDLE hFile = CreateFileW(path.wstring().c_str(),
                                   GENERIC_WRITE,
                                   FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   NULL, OPEN_EXISTING,
                                   FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE) return false;
        CloseHandle(hFile);
        return true;
#else
        auto perms = fs::status(path).permissions();
        return (perms & fs::perms::owner_write) != fs::perms::none;
#endif
    }
} 

FileValidationResult FileValidator::validate(const std::string& pathStr) const {
    fs::path path(pathStr);

    if (!fs::exists(path)) {
        std::cerr << "Файл не существует: " << pathStr << '\n';
        return FileValidationResult::ERR;
    }

    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) {
        if (ec) std::cerr << "Ошибка проверки типа файла: " << ec.message() << '\n';
        else std::cerr << "Не является обычным файлом: " << pathStr << '\n';
        return FileValidationResult::SKIP;
    }

    if (!hasWritePermission(path)) {
        std::cerr << "Нет прав на запись (файл только для чтения или недоступен): " << pathStr << '\n';
        return FileValidationResult::SKIP;
    }

    if (isHiddenOrSystem(path)) {
        std::cerr << "Скрытый или системный файл, пропускаем: " << pathStr << '\n';
        return FileValidationResult::SKIP;
    }


    return FileValidationResult::OK;
}