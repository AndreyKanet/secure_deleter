/**
 * @file SecureDeleter.h
 * @brief Класс, реализующий безопасное удаление файла (перезапись + верификация + удаление).
 * @date 2026
 */

#ifndef SECUREDELETER_H
#define SECUREDELETER_H

#include <string>
#include "utils/common.h"

/**
 * @brief Безопасный удалитель файлов.
 * 
 * Выполняет перезапись содержимого файла заданным паттерном указанное число раз,
 * затем верифицирует перезапись и, если успешно, удаляет файл.
 */
class SecureDeleter {
public:
    /**
     * @brief Полностью безопасно удалить файл.
     * @param path    Путь к файлу.
     * @param pattern Паттерн перезаписи.
     * @param passes  Количество проходов (будет скорректировано до [1..MAX_PASSES]).
     * @return Структура DeletionResult с результатом операции.
     */
    [[nodiscard]] DeletionResult deleteSecurely(const std::string& path,
                                                OverwritePattern pattern,
                                                int passes);

    /**
     * @brief Перезаписать файл без последующего удаления.
     * @param path    Путь к файлу.
     * @param pattern Паттерн перезаписи.
     * @param passes  Количество проходов.
     * @return true, если перезапись выполнена успешно, иначе false.
     * @throw std::runtime_error При ошибках открытия, записи или синхронизации.
     */
    bool overwrite(const std::string& path, OverwritePattern pattern, int passes);

    /**
     * @brief Проверить, что файл полностью перезаписан заданным паттерном.
     * @param path    Путь к файлу.
     * @param pattern Ожидаемый паттерн.
     * @return true, если верификация прошла успешно, иначе false.
     * @throw std::runtime_error При ошибках чтения.
     */
    bool verify(const std::string& path, OverwritePattern pattern) const;

private:
    /**
     * @brief Выполнить один проход перезаписи.
     * @param file       Открытый поток файла (на чтение и запись).
     * @param fileSize   Размер файла.
     * @param pattern    Паттерн.
     * @param passNumber Номер прохода (для сообщений об ошибках).
     * @param path       Путь к файлу (для сообщений).
     * @throw std::runtime_error При ошибках позиционирования, записи или сброса.
     */
    void writeSinglePass(std::fstream& file, std::streamsize fileSize,
                         OverwritePattern pattern, int passNumber,
                         const std::string& path);
};

#endif