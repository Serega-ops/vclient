/**
 * @file interface.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль разбора параметров командной строки клиента
 * @details Реализует интерфейс командной строки с параметрами:
 *          -a/--address (адрес сервера, обязательный),
 *          -p/--port (порт, по умолчанию 33333),
 *          -i/--input (входной текстовый файл, обязательный),
 *          -o/--output (выходной бинарный файл, обязательный),
 *          -c/--config (файл аутентификации, по умолчанию ~/.config/vclient.conf),
 *          -h/--help (справка).
 *          Использует библиотеку boost::program_options.
 */
#pragma once
#include <boost/program_options.hpp>
#include <string>
#include "params.h"

namespace po = boost::program_options;

/**
 * @brief Класс управления интерфейсом командной строки
 */
class Interface {
private:
    po::options_description desc; ///< Описание допустимых опций
    po::variables_map vm;         ///< Карта переменных после парсинга
    Params params;                ///< Результаты парсинга

public:
    /**
     * @brief Конструктор, инициализирующий парсер
     * @details Добавляет все параметры командной строки согласно ТЗ
     */
    Interface();

    /**
     * @brief Разбор параметров командной строки
     * @param[in] argc Количество аргументов
     * @param[in] argv Массив строк аргументов
     * @return true если разбор успешен, false если запрошена справка
     * @throw po::required_option если отсутствует обязательный параметр
     * @throw po::unknown_option если передан неизвестный параметр
     */
    bool parse(int argc, const char** argv);

    /**
     * @brief Получение строки справки
     * @return Строка с описанием всех параметров
     */
    std::string getDescription() const;

    /**
     * @brief Получение структуры параметров
     * @return Структура Params с заполненными полями
     */
    Params getParams() const;
};
