#pragma once
#include <exception>
#include <string>

class InputError : public std::exception {
    std::string msg;
public:
    explicit InputError(const std::string& m) : msg("Ошибка ввода: " + m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class InvalidIndexError : public std::exception {
    std::string msg;
public:
    explicit InvalidIndexError(const std::string& m) : msg("Недопустимый индекс: " + m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class EmptyRegistryError : public std::exception {
public:
    const char* what() const noexcept override { return "Реестр пуст"; }
};

class FileOpenError : public std::exception {
    std::string msg;
public:
    explicit FileOpenError(const std::string& m) : msg("Не удалось открыть файл: " + m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class NotFoundError : public std::exception {
    std::string msg;
public:
    explicit NotFoundError(const std::string& m) : msg("Ничего не найдено: " + m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};