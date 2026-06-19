#include <gtest/gtest.h>
#include "utils/Config.h"

TEST(ConfigTest, DefaultPaths) {
    auto& cfg = Config::getInstance();
    EXPECT_EQ(cfg.getLogDir(), fs::path("logs"));
    EXPECT_EQ(cfg.getLogFile(), fs::path("logs/audit.csv"));
}

TEST(ConfigTest, ParseCommandLine) {
    char* argv[] = { (char*)"prog", (char*)"--log-dir", (char*)"/tmp/mylogs", (char*)"--log-file", (char*)"/tmp/mylogs/test.csv" };
    int argc = 5;
    auto& cfg = Config::getInstance();
    cfg.parseCommandLine(argc, argv);
    EXPECT_EQ(cfg.getLogDir(), fs::path("/tmp/mylogs"));
    EXPECT_EQ(cfg.getLogFile(), fs::path("/tmp/mylogs/test.csv"));
}

TEST(ConfigTest, SetLogDir) {
    auto& cfg = Config::getInstance();
    cfg.setLogDir("custom_logs");
    EXPECT_EQ(cfg.getLogDir(), fs::path("custom_logs"));
    EXPECT_EQ(cfg.getLogFile(), fs::path("custom_logs/audit.csv"));
}

TEST(ConfigTest, SetLogFile) {
    auto& cfg = Config::getInstance();
    cfg.setLogFile("backup/secure.csv");
    EXPECT_EQ(cfg.getLogFile(), fs::path("backup/secure.csv"));
    EXPECT_EQ(cfg.getLogDir(), fs::path("backup"));
}