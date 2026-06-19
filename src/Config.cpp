/**
 * @file Config.cpp
 * @brief Реализация класса Config.
 * @date 2026
 */
#include "utils/Config.h"
#include <cstring>

Config& Config::getInstance() {
    static Config instance;
    return instance;
}

void Config::parseCommandLine(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--log-dir") == 0 && i + 1 < argc) {
            setLogDir(argv[++i]);
        } else if (std::strcmp(argv[i], "--log-file") == 0 && i + 1 < argc) {
            setLogFile(argv[++i]);
        }
    }
}

void Config::setLogDir(const std::string& dir) {
    log_dir_ = dir;
    log_file_ = log_dir_ / "audit.csv";
}

void Config::setLogFile(const std::string& file) {
    log_file_ = file;
    log_dir_ = log_file_.parent_path();
}