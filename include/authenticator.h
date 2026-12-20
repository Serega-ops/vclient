/**
 * @file authenticator.h
 * @author Китаев С.С.
 * @version 1.0
 * @date 02.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Клиентский модуль аутентификации по схеме «соль-хеш»
 * @details Реализует формирование сообщения аутентификации вида
 *          LOGIN ‖ SALT16 ‖ HASH согласно п. 4.2.3 ТЗ.
 *          Использует хеш-функцию SHA-224 из библиотеки Crypto++.
 *          Соль генерируется клиентом (64 бита, 16 hex-цифр,
 *          дополняется '0' слева).
 */
#pragma once
#include <string>
#include <utility>

/**
 * @brief Класс формирования аутентификационных данных
 */
class Authenticator {
private:
    std::string login;    ///< Логин пользователя
    std::string password; ///< Пароль пользователя

public:
    /**
     * @brief Конструктор, читающий учётные данные из файла конфига
     * @param[in] configPath Путь к файлу конфига (формат login:password)
     * @throw AuthError если файл не найден или формат неверен
     */
    explicit Authenticator(const std::string& configPath);

    /**
     * @brief Генерация случайной соли SALT16
     * @details Генерирует 8 случайных байт и преобразует в 16 hex-символов.
     *          При необходимости дополняет строку нулями слева до длины 16.
     * @return Строка из 16 hex-символов
     */
    static std::string makeSalt();

    /**
     * @brief Вычисление хеша SHA-224 от конкатенации соли и пароля
     * @param[in] salt16 Соль (16 hex символов)
     * @param[in] password Пароль пользователя
     * @return Хеш в виде hex-строки заглавными буквами
     */
    static std::string makeHash(const std::string& salt16, const std::string& password);

    /**
     * @brief Формирование полного сообщения аутентификации
     * @return Строка вида LOGIN ‖ SALT16 ‖ HASH для отправки на сервер
     */
    std::string buildMessage() const;
};
