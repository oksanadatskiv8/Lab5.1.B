#include "FuzzyNumber.h"
#include <sstream>

FuzzyNumber::FuzzyNumber() : x(0), l(0), r(0) {}

FuzzyNumber::FuzzyNumber(double x, double l, double r) throw(FuzzyNumberException, MyException, std::out_of_range) {
    if (l < 0 || r < 0)
        throw FuzzyNumberException("L and R must be non-negative!"); // Нащадок стандартного
    this->x = x;
    this->l = l;
    this->r = r;
}

FuzzyNumber::FuzzyNumber(const FuzzyNumber& other) : x(other.x), l(other.l), r(other.r) {}

void FuzzyNumber::setL(double value) throw(MyException) {
    if (value < 0) throw MyException("Error: Distance L cannot be negative"); // Власний виняток
    l = value;
}

void FuzzyNumber::setR(double value) throw(MyException) {
    if (value > 100) throw std::out_of_range("R is too large!"); // Стандартний виняток
    r = value;
}

bool FuzzyNumber::Init(double x, double l, double r) {
    if (l >= 0 && r >= 0) {
        this->x = x;
        this->l = l;
        this->r = r;
        return true;
    }
    return false;
}

void FuzzyNumber::Read() {
    double tx, tl, tr;
    std::cout << "Enter x, l, r: ";
    std::cin >> tx >> tl >> tr;
    if (!Init(tx, tl, tr)) {
        throw FuzzyNumberException("Invalid input values!");
    }
}

void FuzzyNumber::Display() const {
    std::cout << toString() << std::endl;
}

std::string FuzzyNumber::toString() const {
    std::stringstream ss;
    ss << "(" << x - l << ", " << x << ", " << x + r << ")";
    return ss.str();
}

FuzzyNumber& FuzzyNumber::operator=(const FuzzyNumber& other) {
    x = other.x;
    l = other.l;
    r = other.r;
    return *this;
}

FuzzyNumber::operator std::string() const {
    return toString();
}

// Інкремент/Декремент (змінюємо центр числа)
FuzzyNumber& FuzzyNumber::operator++() { ++x; return *this; }
FuzzyNumber FuzzyNumber::operator++(int) { FuzzyNumber tmp(*this); ++x; return tmp; }
FuzzyNumber& FuzzyNumber::operator--() { --x; return *this; }
FuzzyNumber FuzzyNumber::operator--(int) { FuzzyNumber tmp(*this); --x; return tmp; }

// Бінарні операції (за формулами з фото)
FuzzyNumber operator+(const FuzzyNumber& A, const FuzzyNumber& B) {
    return FuzzyNumber(A.x + B.x, A.l + B.l, A.r + B.r);
}

FuzzyNumber operator*(const FuzzyNumber& A, const FuzzyNumber& B) {
    double newX = A.x * B.x;
    double newL = A.x * B.l + B.x * A.l - A.l * B.l;
    double newR = A.x * B.r + B.x * A.r + A.r * B.r;
    return FuzzyNumber(newX, newL, newR);
}

std::ostream& operator<<(std::ostream& out, const FuzzyNumber& obj) {
    out << obj.toString();
    return out;
}

std::istream& operator>>(std::istream& in, FuzzyNumber& obj) {
    in >> obj.x >> obj.l >> obj.r;
    return in;
}