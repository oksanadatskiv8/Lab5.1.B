#pragma once
#include <string>
#include <stdexcept>


class MyException {
    std::string message;
public:
    MyException(const std::string& msg) : message(msg) {}
    std::string what() const { return message; }
};


class FuzzyNumberException : public std::invalid_argument {
public:
    FuzzyNumberException(const char* msg) : std::invalid_argument(msg) {}
};
