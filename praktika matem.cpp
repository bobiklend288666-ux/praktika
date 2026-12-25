#include <iostream>
#include <windows.h>
#include <iomanip>
#include <cmath>
#include <vector>
#include <string>
#include <clocale>

//Интегрируемая функция f(x) = e^x
double f(double x)
{
    return std::exp(x);
}

//Метод средних прямоугольников
double middleRectangles(double (*func)(double), double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;

    for (int i = 0; i < n; i++)
    {
        double x = a + (i + 0.5) * h;
        sum += func(x);
    }
    return h * sum;
}

//Метод трапеций
double trapezoid(double (*func)(double), double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = (func(a) + func(b)) / 2.0;

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        sum += func(x);
    }
    return h * sum;
}

//Метод Симпсона
double simpson(double (*func)(double), double a, double b, int n)
{
    if (n % 2 != 0)
    {
        n++;
    }

    double h = (b - a) / n;
    double sum = func(a) + func(b);
    for (int i = 1; i < n; i++)
    {
        double x = a + i * h;

        if (i % 2 == 0)
        {
            sum += 2.0 * func(x);
        }
        else
        {
            sum += 4.0 * func(x);
        }
        return (h / 3.0) * sum;
    }
}

//Точка входа в программу
int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    double a = 0.0;
    double b = 1.0;

    double exact = std::exp(1.0) - 1.0;
    std::vector<int> nValues = { 4, 8, 16, 32, 64 };
    std::cout << std::fixed << std::setprecision(10);

    std::cout << "Точное значение интеграла: " << exact << "\n\n";
    std::cout << std::left
        << std::setw(8) << "n"
        << std::setw(17) << "Прямоугольники   "
        << std::setw(17) << "Трапеции         "
        << std::setw(17) << "Симпсон"
        << "\n";

    std::cout << std::string(59, '-') << "\n";

    double prevRectError = 0;
    double prevTrapError = 0;
    double prevSimpError = 0;

    for (int n : nValues)
    {

        double rect = middleRectangles(f, a, b, n);
        double trap = trapezoid(f, a, b, n);
        double simp = simpson(f, a, b, n);

        double rectError = std::abs(exact - rect);
        double trapError = std::abs(exact - trap);
        double simpError = std::abs(exact - simp);

        std::cout << std::setw(8) << n << std::setw(17) << rect << std::setw(17) << trap << std::setw(17) << simp << "\n";

        if (prevRectError != 0)
        {
            std::cout << "\nОтношение погрешностей при n = " << n / 2 << " и " << n << ":\n";
            std::cout << "Прямоугольники: " << prevRectError / rectError << "\n";
            std::cout << "Трапеции: " << prevTrapError / trapError << "\n";
            std::cout << "Симпсон: " << prevSimpError / simpError << "\n\n";
        }
        prevRectError = rectError;
        prevTrapError = trapError;
        prevSimpError = simpError;
    }


    return 0;
}