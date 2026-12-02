/**
 * @file communicator.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Модуль сетевого взаимодействия клиента с сервером
 * @details Реализует TCP-сессию обмена данными согласно п. 4.2.3 ТЗ:
 *          1. Установка соединения с сервером;
 *          2. Аутентификация клиента (SHA-224);
 *          3. Передача числовых векторов в бинарном формате;
 *          4. Прием результатов (double);
 *          5. Завершение соединения.
 */
#pragma once
#include <string>
#include <vector>
#include <sys/socket.h>
#include <netinet/in.h>
#include "params.h"

/**
 * @brief Класс сетевого взаимодействия клиента с сервером
 */
class Communicator {
private:
    int socket_fd;                    ///< Дескриптор сокета
    std::string server_addr;          ///< Адрес сервера
    int server_port;                  ///< Порт сервера
    std::unique_ptr<sockaddr_in> addr; ///< Адресная структура

    /**
     * @brief Создание сокета
     * @throw std::system_error при ошибке создания сокета
     */
    void createSocket();

    /**
     * @brief Установка соединения с сервером
     * @throw std::system_error при ошибке соединения
     */
    void connectToServer();

    /**
     * @brief Отправка текстовых данных
     * @param[in] message Строка для отправки
     * @throw std::system_error при ошибке отправки
     */
    void sendText(const std::string& message);

    /**
     * @brief Прием текстовых данных
     * @return Принятая строка
     * @throw std::system_error при ошибке приема
     */
    std::string receiveText();

    /**
     * @brief Отправка бинарных данных
     * @param[in] data Указатель на данные
     * @param[in] size Размер данных в байтах
     * @throw std::system_error при ошибке отправки
     */
    void sendBinary(const void* data, size_t size);

    /**
     * @brief Прием бинарных данных
     * @param[out] data Буфер для приема
     * @param[in] size Размер буфера в байтах
     * @throw std::system_error при ошибке приема
     */
    void receiveBinary(void* data, size_t size);

public:
    /**
     * @brief Конструктор
     * @param[in] addr Адрес сервера
     * @param[in] port Порт сервера
     */
    Communicator(const std::string& addr, int port);

    /**
     * @brief Деструктор, закрывающий сокет
     */
    ~Communicator();

    /**
     * @brief Выполнение аутентификации на сервере
     * @param[in] login Логин пользователя
     * @param[in] password Пароль пользователя
     * @throw AuthException при неуспешной аутентификации
     */
    void authenticate(const std::string& login, const std::string& password);

    /**
     * @brief Передача векторов и получение результатов
     * @param[in] vectors Матрица входных векторов
     * @return Вектор результатов вычислений (double)
     * @throw NetworkException при ошибках обмена данными
     */
    std::vector<double> exchangeData(const std::vector<std::vector<double>>& vectors);

    /**
     * @brief Завершение соединения
     */
    void disconnect();
};
