/**
 * @file data_writer.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль записи результатов в бинарный файл
 * @details Записывает результаты вычислений в бинарный файл формата:
 *          - первые 4 байта: uint32_t (количество результатов);
 *          - далее: массив double (по 8 байт каждый).
 */
#pragma once
#include <string>
#include <vector>
#include <fstream>

/**
 * @brief Класс записи результатов в бинарный файл
 */
class DataWriter {
private:
    std::ofstream f;    ///< Поток записи файла
    std::string filename; ///< Путь к выходному файлу

public:
    /**
     * @brief Конструктор
     * @param[in] fname Путь к выходному бинарному файлу
     */
    explicit DataWriter(const std::string& fname);

    /**
     * @brief Запись результатов в файл
     * @param[in] results Вектор результатов типа double
     * @throw IOError если файл не удалось создать/записать
     */
    void write(const std::vector<double>& results);

    /**
     * @brief Закрытие файла
     */
    void close();
};
