/**
 * @file errors.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Исключения для клиентского приложения
 * @details Содержит иерархию исключений для обработки ошибок
 *          чтения файлов, сетевых ошибок и ошибок аутентификации.
 */
#pragma once
#include <stdexcept>
#include <string>

/**
 * @brief Базовое исключение клиента
 */
class ClientException : public std::runtime_error {
public:
    explicit ClientException(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Исключение ошибки чтения файла
 */
class FileReadException : public ClientException {
public:
    /**
     * @brief Конструктор
     * @param[in] filename Имя файла, при чтении которого произошла ошибка
     * @param[in] detail Детали ошибки
     */
    FileReadException(const std::string& filename, const std::string& detail);
};

/**
 * @brief Исключение ошибки аутентификации
 */
class AuthException : public ClientException {
public:
    explicit AuthException(const std::string& msg) : ClientException(msg) {}
};

/**
 * @brief Исключение сетевой ошибки
 */
class NetworkException : public ClientException {
public:
    explicit NetworkException(const std::string& msg) : ClientException(msg) {}
};
