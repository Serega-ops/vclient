/**
 * @file data_reader.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль чтения входных данных из текстового файла
 * @details Читает числовые векторы из текстового файла формата:
 *          - первая строка: количество векторов (uint32_t);
 *          - далее: размер вектора и его значения (double) через пробел.
 */
#pragma once
#include <string>
#include <vector>
#include <fstream>

using DataVectors = std::vector<std::vector<double>>;

/**
 * @brief Класс чтения входных данных
 */
class DataReader {
private:
    std::ifstream f;    ///< Поток чтения файла
    std::string filename; ///< Путь к входному файлу

public:
    /**
     * @brief Конструктор
     * @param[in] fname Путь к входному текстовому файлу
     */
    explicit DataReader(const std::string& fname);

    /**
     * @brief Чтение данных из файла
     * @return Вектор векторов double (матрица данных)
     * @throw IOError если файл не найден или формат неверен
     */
    DataVectors read();
};
