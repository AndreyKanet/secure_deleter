/**
 * @file Config.h
 * @brief Класс для хранения конфигурационных параметров программы (синглтон).
 * @date 2026
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <filesystem>

/**
 * @brief Класс-синглтон для управления настройками.
 * 
 * Хранит пути к директории и файлу логов. Поддерживает парсинг аргументов командной строки.
 */
class Config {
public:
    /**
     * @brief Получить единственный экземпляр конфигурации.
     * @return Ссылка на объект Config.
     */
    static Config& getInstance();

    /**
     * @brief Разобрать аргументы командной строки и применить настройки.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов.
     * 
     * Поддерживаются ключи:
     *   --log-dir <путь>  — задаёт директорию для логов (файл audit.csv внутри неё).
     *   --log-file <путь> — задаёт полный путь к файлу лога.
     */
    void parseCommandLine(int argc, char* argv[]);

    /**
     * @brief Получить путь к директории логов.
     * @return Объект std::filesystem::path.
     */
    std::filesystem::path getLogDir() const { return log_dir_; }

    /**
     * @brief Получить путь к файлу лога.
     * @return Объект std::filesystem::path.
     */
    std::filesystem::path getLogFile() const { return log_file_; }

    /**
     * @brief Установить директорию логов.
     * @param dir Путь к директории. Файл лога будет называться audit.csv внутри неё.
     */
    void setLogDir(const std::string& dir);

    /**
     * @brief Установить полный путь к файлу лога.
     * @param file Путь к файлу. Директория будет извлечена из пути.
     */
    void setLogFile(const std::string& file);

private:
    Config() = default; /**< Приватный конструктор (синглтон). */

    std::filesystem::path log_dir_ = "logs";         /**< Директория логов по умолчанию. */
    std::filesystem::path log_file_ = "logs/audit.csv"; /**< Файл лога по умолчанию. */
};

#endif