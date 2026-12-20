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
#include <cstdint>

/**
 * @brief Класс сетевого взаимодействия клиента с сервером
 */
class Communicator {
private:
    int sock; ///< Дескриптор сокета

    /**
     * @brief Отправка всех байт
     * @param[in] data Указатель на данные
     * @param[in] size Размер данных в байтах
     * @throw NetworkError при ошибке отправки
     */
    void sendAll(const void* data, size_t size);

    /**
     * @brief Приём всех байт
     * @param[out] data Буфер для приёма
     * @param[in] size Размер буфера в байтах
     * @throw NetworkError при ошибке приёма
     */
    void recvAll(void* data, size_t size);

public:
    /**
     * @brief Конструктор, устанавливающий TCP-соединение
     * @param[in] address Адрес сервера
     * @param[in] port Порт сервера
     * @throw NetworkError при ошибке создания сокета или соединения
     */
    Communicator(const std::string& address, uint16_t port);

    /**
     * @brief Деструктор, закрывающий сокет
     */
    ~Communicator();

    /**
     * @brief Отправка текстового сообщения
     * @param[in] s Строка для отправки
     * @throw NetworkError при ошибке отправки
     */
    void sendText(const std::string& s);

    /**
     * @brief Приём текстового ответа
     * @return Принятая строка
     * @throw NetworkError при ошибке приёма
     * @throw AuthError при получении строки «ERR»
     */
    std::string recvText();

    /**
     * @brief Отправка 32-битного целого
     * @param[in] v Значение для отправки
     * @throw NetworkError при ошибке отправки
     */
    void sendU32(uint32_t v);

    /**
     * @brief Приём 32-битного целого
     * @return Принятое значение
     * @throw NetworkError при ошибке приёма
     */
    uint32_t recvU32();

    /**
     * @brief Отправка массива double
     * @param[in] v Вектор значений
     * @throw NetworkError при ошибке отправки
     */
    void sendDoubles(const std::vector<double>& v);

    /**
     * @brief Приём одного значения double
     * @return Принятое значение
     * @throw NetworkError при ошибке приёма
     */
    double recvDouble();

    /**
     * @brief Закрытие сокета
     */
    void close();
};
