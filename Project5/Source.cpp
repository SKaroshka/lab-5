#include <iostream>
#include <fstream>
#include <locale>
#include <stdexcept>
using namespace std;


bool checkValidParams(double a, double b, double h, int n)
{
	if (h <= 0)
		throw invalid_argument("Step h must be greater than zero.");
	if (a > b)
		throw invalid_argument("Start value 'a' cannot be greater than 'b'.");
	if (n - 1 < 1)
		throw invalid_argument("Invalid value of n. Must be >= 2.");
	return true;
}


double calculate(double x, int n)
{

	double y = 0;

	if (x <= 0)
	{
		double sum = 0;
		for (int i = 2; i <= n - 1; i++)
		{
			sum += x / i;
		}
		y = sum;
	}
	else
	{
		if (n - 1 < 1)
			throw invalid_argument("Invalid value of n. Must be >= 2.");

		double sum = 0;
		for (int i = 0; i <= n - 1; i++)
		{
			double sum_1 = 0;
			for (int j = 0; j <= i; j++)
			{
				if (j + x == 0)
					throw runtime_error("Division by zero (j + x = 0)");

				sum_1 += static_cast<double>(i) / (j + x);
			}
			sum += sum_1;
		}
		y = sum;
	}

	return y;
}


int main()
{
	setlocale(LC_ALL, "Ukrainian");

	try
	{
		double a, b, h, y;
		int n;

		cout << "Введіть значення: a, b, h, n: ";
		cin >> a >> b >> h >> n;

		if (!cin)
			throw runtime_error("Invalid input format.");


		checkValidParams(a, b, h, n);


		for (double x = a; x <= b; x += h)
		{
			y = calculate(x, n);
			cout << "x = " << x << "\t" << "  y = " << y << endl;

		}
	}
	catch (const exception& e)
	{
		cerr << "Помилка: " << e.what() << endl;
	}

	return 0;
}
