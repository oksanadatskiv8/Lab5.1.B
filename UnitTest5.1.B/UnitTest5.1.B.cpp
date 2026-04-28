#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab5.1.B/FuzzyNumber.h"
#include "../Lab5.1.B/FuzzyNumber.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FuzzyNumberTests
{
	TEST_CLASS(FuzzyNumberTests)
	{
	public:

		TEST_METHOD(TestConstructorAndGetters)
		{
			// Arrange & Act
			FuzzyNumber fn(5.0, 1.0, 2.0);

			// Assert
			Assert::AreEqual(5.0, fn.getX());
			Assert::AreEqual(1.0, fn.getL());
			Assert::AreEqual(2.0, fn.getR());
		}

		TEST_METHOD(TestAdditionOperator)
		{
			// Формула: x = xA+xB, l = lA+lB, r = rA+rB
			FuzzyNumber a(5.0, 1.0, 2.0);
			FuzzyNumber b(3.0, 0.5, 1.5);

			FuzzyNumber c = a + b;

			Assert::AreEqual(8.0, c.getX());
			Assert::AreEqual(1.5, c.getL());
			Assert::AreEqual(3.5, c.getR());
		}

		TEST_METHOD(TestMultiplicationOperator)
		{
			// Тестуємо складну формулу множення з методички
			FuzzyNumber a(2.0, 1.0, 1.0);
			FuzzyNumber b(3.0, 1.0, 2.0);

			FuzzyNumber c = a * b;

			// Розрахунок вручну для перевірки:
			// x = 2*3 = 6
			// l = (2*1) + (3*1) - (1*1) = 4
			// r = (2*2) + (3*1) + (1*2) = 9
			Assert::AreEqual(6.0, c.getX());
			Assert::AreEqual(4.0, c.getL());
			Assert::AreEqual(9.0, c.getR());
		}

		TEST_METHOD(TestPrefixIncrement)
		{
			FuzzyNumber a(5.0, 1.0, 2.0);
			++a;
			// Має змінитись тільки центр (x)
			Assert::AreEqual(6.0, a.getX());
			Assert::AreEqual(1.0, a.getL());
		}

		TEST_METHOD(TestExceptions)
		{
			FuzzyNumber fn;

			// 1. Перевірка власного винятку (помилка при L < 0)
			auto funcL = [&fn] { fn.setL(-5.0); };
			Assert::ExpectException<MyException>(funcL);

			// 2. Перевірка стандартного винятку (помилка при R > 100)
			auto funcR = [&fn] { fn.setR(150.0); };
			Assert::ExpectException<std::out_of_range>(funcR);

			// 3. Перевірка винятку-нащадка в конструкторі
			auto funcConst = [] { FuzzyNumber errFn(5.0, -1.0, 1.0); };
			Assert::ExpectException<FuzzyNumberException>(funcConst);
		}
	};
}