#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include "utils/AuditLogger.h"
#include "utils/Config.h"

namespace fs = std::filesystem;

class AuditLoggerTest : public ::testing::Test {
protected:
    void SetUp() override {
        test_dir_ = fs::temp_directory_path() / "secure_deleter_test";
        fs::create_directory(test_dir_);
        log_file_ = test_dir_ / "audit.csv";

        auto& cfg = Config::getInstance();
        original_log_dir_ = cfg.getLogDir();
        original_log_file_ = cfg.getLogFile();
        cfg.setLogFile(log_file_.string());
    }

    void TearDown() override {
        auto& cfg = Config::getInstance();
        cfg.setLogDir(original_log_dir_.string());
        cfg.setLogFile(original_log_file_.string());
        fs::remove_all(test_dir_);
    }

    fs::path test_dir_;
    fs::path log_file_;
    fs::path original_log_dir_;
    fs::path original_log_file_;
};

TEST_F(AuditLoggerTest, LogDeletionResult) {

    auto& cfg = Config::getInstance();
    cfg.setLogFile(log_file_.string());

    AuditLogger logger;
    DeletionResult result;
    result.success = true;
    result.path = "test.txt";
    result.passes_performed = 3;
    result.pattern_used = OverwritePattern::ZERO;
    logger.log(result);

    std::ifstream ifs(log_file_);
    ASSERT_TRUE(ifs.is_open());
    std::string line;
    std::getline(ifs, line); // заголовок
    std::getline(ifs, line); // запись
    EXPECT_TRUE(line.find("test.txt") != std::string::npos);
    EXPECT_TRUE(line.find("ZERO") != std::string::npos);
    EXPECT_TRUE(line.find("3") != std::string::npos);
    EXPECT_TRUE(line.find("SUCCESS") != std::string::npos);
}

TEST_F(AuditLoggerTest, LogMessage) {
    auto& cfg = Config::getInstance();
    cfg.setLogFile(log_file_.string());
    AuditLogger logger;
    logger.log("Some info message");

    std::ifstream ifs(log_file_);
    std::string line;
    std::getline(ifs, line); // заголовок
    std::getline(ifs, line);
    EXPECT_TRUE(line.find("INFO") != std::string::npos);
    EXPECT_TRUE(line.find("Some info message") != std::string::npos);
}