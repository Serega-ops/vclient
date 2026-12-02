/**
 * @file authenticator.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Клиентский модуль аутентификации по схеме "соль-хеш"
 * @details Реализует формирование сообщения аутентификации вида
 *          MSGAUTH = LOGIN || SALT16 || HASH16 согласно п. 4.2.3 ТЗ.
 *          Использует хеш-функцию SHA-224 из библиотеки Crypto++.
 *          Соль генерируется клиентом (64 бита, 16 hex-цифр,
 *          дополняется '0' слева).
 */
#pragma once
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/osrng.h>
#include <cryptopp/hex.h>

/**
 * @brief Класс формирования аутентификационных данных
 */
class Authenticator {
public:
    /**
     * @brief Генерация случайной соли SALT16
     * @details Генерирует 8 случайных байт и преобразует в 16 hex-символов.
     *          При необходимости дополняет строку нулями слева до длины 16.
     * @return Строка из 16 hex-символов
     */
    static std::string generateSalt();

    /**
     * @brief Вычисление хеша SHA-224 от конкатенации соли и пароля
     * @param[in] salt Соль (16 hex символов)
     * @param[in] password Пароль пользователя
     * @return Хеш в виде hex-строки
     */
    static std::string computeHash(const std::string& salt, const std::string& password);

    /**
     * @brief Формирование полного сообщения аутентификации
     * @param[in] login Логин пользователя
     * @param[in] password Пароль пользователя
     * @return Строка вида "LOGIN+SALT16+HASH" для отправки на сервер
     */
    static std::string buildAuthMessage(const std::string& login, const std::string& password);

    /**
     * @brief Чтение учетных данных из файла конфига
     * @param[in] config_path Путь к файлу конфига (формат login:password)
     * @return Пара логин/пароль
     * @throw std::ios_base::failure если файл не найден или формат неверен
     */
    static std::pair<std::string, std::string> readCredentials(const std::string& config_path);
};
