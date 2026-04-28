#pragma once
#include <iostream>
#include <string>
#include "Exceptions.h" 

class FuzzyNumber {
private:
    double x, l, r;

public:
    // Конструктори
    FuzzyNumber();
    FuzzyNumber(double x, double l, double r) throw(FuzzyNumberException, MyException, std::out_of_range);
    FuzzyNumber(const FuzzyNumber& other);

    // Методи доступу з контролем
    void setX(double value) { x = value; }
    void setL(double value) throw(MyException);
    void setR(double value) throw(MyException);
    double getX() const { return x; }
    double getL() const { return l; }
    double getR() const { return r; }

    bool Init(double x, double l, double r);
    void Read();
    void Display() const;
    std::string toString() const;

    // Перевантаження операцій (методи класу)
    FuzzyNumber& operator=(const FuzzyNumber& other);
    operator std::string() const;

    // Інкремент/Декремент 
    FuzzyNumber& operator++();    // префіксний
    FuzzyNumber operator++(int); // постфіксний
    FuzzyNumber& operator--();    // префіксний
    FuzzyNumber operator--(int); // постфіксний

    // Перевантаження як дружні функції
    friend FuzzyNumber operator+(const FuzzyNumber& A, const FuzzyNumber& B);
    friend FuzzyNumber operator*(const FuzzyNumber& A, const FuzzyNumber& B);
    friend std::ostream& operator<<(std::ostream& out, const FuzzyNumber& obj);
    friend std::istream& operator>>(std::istream& in, FuzzyNumber& obj);
};