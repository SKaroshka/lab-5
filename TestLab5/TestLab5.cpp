#include "pch.h"
#include "CppUnitTest.h"
#include "../Project5/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;
namespace UnitTestProject
{
	TEST_CLASS(Calculate_Tests)
	{
	public:

		// ✅ calculate(): x <= 0
		TEST_METHOD(calculate_negativeX_simple_expectedSum)
		{
			double x = -2; double n = 4;
			double expected = -1.6667; // (-2)/2 + (-2)/3 = -1.6667
			double actual = calculate(x, n);
			Assert::AreEqual(expected, actual, 0.0001);
		}

		// ✅ calculate(): x > 0
		TEST_METHOD(calculate_positiveX_basic_expectedSum)
		{
			double x = 1; double n = 3;
			double expected = 5.1667;  // i=0: 0;   i=1: (1/1 + 1/2)=1.5;   i=2: (2/1 + 2/2 + 2/3)=3.6667;   sum=5.1667
			double actual = calculate(x, n);
			Assert::AreEqual(expected, actual, 0.0001);
		}

		// ❌ calculate(): invalid n 
		TEST_METHOD(calculate_invalidN_expectedException) //обчислити недійсний n, очікуваний виняток
		{
			try
			{
				double x = 1; double n = 1;
				calculate(x, n);
				Assert::Fail();
			}
			catch (const invalid_argument&)
			{
				Assert::IsTrue(true);
			}
		}

		// ❌ calculate(): division by zero (тест на виняток)
		/*TEST_METHOD(calculate_divisionByZero_expectedException) //обчислення ділення на нуль, очікуваний виняток
		{
			try
			{
				double x = 0; double n = 3;
				calculate(x, n);
				Assert::Fail();
			}
			catch (const runtime_error&)
			{
				Assert::IsTrue(true);
			}

		}*/
	};

	// 🔹 Тести для checkValidParams()
	TEST_CLASS(CheckValidParamsTests)
	{
	public:

		// ✅ Всі параметри правильні (тест на відсутність винятку)
		TEST_METHOD(checkValidParams_validData_exceptionNotThrown) //перевірте дійсні параметри, дійсні дані, виняток не викликано
		{
			try
			{
				// Виклик функції з коректними даними: a, b, h, n
				checkValidParams(0, 5, 1, 4);
				Assert::IsTrue(true);
			}
			catch (...)
			{
				Assert::Fail();
			}
		}

		// ❌ Неправильний h (тест на виняток)
		TEST_METHOD(checkValidParams_invalidH_expectedException) //перевірте дійсні параметри недійсна h очікується виняток
		{
			try
			{
				checkValidParams(0, 5, 0, 4); // h = 0
				Assert::Fail();
			}
			catch (const std::invalid_argument&)
			{
				Assert::IsTrue(true);
			}
		}

		// ❌ a > b (тест на виняток)
		TEST_METHOD(checkValidParams_aGreaterThanB_expectedException) //Перевірити дійсні параметри a Більше ніж b очікувалося Виняток
		{
			try
			{
				checkValidParams(5, 10, 1, 4); // a > b Зміна значень (10=5, 5=10) Вийнятка немає бути
				Assert::Fail();
			}
			catch (const std::invalid_argument&)
			{
				Assert::IsTrue(true);
			}
		}

		// ❌ n-1 > 1 (тест на виняток)
		TEST_METHOD(checkValidParams_invalidN_expectedException) //перевірте дійсні параметри недійсна n очікується Виняток
		{
			try
			{
				checkValidParams(0, 5, 1, 1); // n = 1
				Assert::Fail();
			}
			catch (const std::invalid_argument&)
			{
				Assert::IsTrue(true);
			}
		}
	};

}
