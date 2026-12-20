/**
 * @file errors.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Исключения для клиентского приложения
 * @details Содержит иерархию исключений для обработки ошибок
 *          чтения файлов, сетевых ошибок, ошибок аутентификации
 *          и ошибок разбора параметров командной строки.
 */
#pragma once
#include <stdexcept>
#include <string>

/**
 * @brief Базовое исключение клиента
 */
class ProgramError : public std::runtime_error {
public:
    explicit ProgramError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Исключение ошибки чтения/записи файла
 */
class IOError : public ProgramError {
public:
    explicit IOError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Исключение ошибки аутентификации
 */
class AuthError : public ProgramError {
public:
    explicit AuthError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Исключение ошибки разбора параметров командной строки
 */
class InterfaceError : public ProgramError {
public:
    explicit InterfaceError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Исключение сетевой ошибки
 */
class NetworkError : public ProgramError {
public:
    explicit NetworkError(const std::string& msg) : ProgramError(msg) {}
};
