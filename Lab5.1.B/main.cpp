#include <iostream>
#include "FuzzyNumber.h"

#pragma pack(push, 1)
struct PackedFuzzy { double x, l, r; };
#pragma pack(pop)

int main() {
    // Демонстрація розмірів
    std::cout << "Size of class (default): " << sizeof(FuzzyNumber) << " bytes" << std::endl;
    std::cout << "Size of struct (pack 1): " << sizeof(PackedFuzzy) << " bytes" << std::endl;

    try {
        // Різні способи створення об'єктів
        FuzzyNumber a(5, 1, 1);
        FuzzyNumber b;
        std::cout << "Enter values for b (x l r): ";
        std::cin >> b;

        std::cout << "A: " << a << std::endl;
        std::cout << "B: " << b << std::endl;

        FuzzyNumber c = a + b;
        std::cout << "A + B = " << c << std::endl;

        FuzzyNumber d = a * b;
        std::cout << "A * B = " << d << std::endl;

        std::cout << "Incrementing A: " << ++a << std::endl;

        // Тестування винятків різними способами
        std::cout << "\n--- Testing Exceptions ---" << std::endl;

        // 1. За посиланням (catch by reference) - стандартний
        try {
            a.setR(500);
        }
        catch (const std::out_of_range& e) {
            std::cout << "Caught (ref): " << e.what() << std::endl;
        }

        // 2. За значенням (catch by value) - власний
        try {
            a.setL(-5);
        }
        catch (MyException e) {
            std::cout << "Caught (val): " << e.what() << std::endl;
        }

        // 3. За вказівником (catch by pointer) - нащадок
        try {
            throw new FuzzyNumberException("Pointer exception test");
        }
        catch (FuzzyNumberException* e) {
            std::cout << "Caught (ptr): " << e->what() << std::endl;
            delete e;
        }

    }
    catch (...) {
        std::cerr << "Unknown error occurred!" << std::endl;
    }

    return 0;
}