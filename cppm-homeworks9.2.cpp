#include <iostream>
#include <numeric>
#include <stdexcept>
#include <Windows.h>

class Fraction
{
private:
    int numerator_;
    int denominator_;

    // Метод для сокращения дроби
    void normalize() 
    {
        if (denominator_ < 0) // Если знаменатель отрицательный, меняем знаки
        { 
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
        int gcd = std::gcd(numerator_, denominator_);
        numerator_ /= gcd;
        denominator_ /= gcd;
    }

public:
    Fraction(int numerator, int denominator) : numerator_(numerator), denominator_(denominator) 
    {
        if (denominator == 0) 
        {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        normalize();
    }

    // Перегрузка оператора сложения
    Fraction operator+(const Fraction& other) const 
    {
        return Fraction(numerator_ * other.denominator_ + other.numerator_ * denominator_,
            denominator_ * other.denominator_);
    }

    // Перегрузка оператора вычитания
    Fraction operator-(const Fraction& other) const 
    {
        return Fraction(numerator_ * other.denominator_ - other.numerator_ * denominator_,
            denominator_ * other.denominator_);
    }

    // Перегрузка оператора умножения
    Fraction operator*(const Fraction& other) const 
    {
        return Fraction(numerator_ * other.numerator_, denominator_ * other.denominator_);
    }

    // Перегрузка оператора деления
    Fraction operator/(const Fraction& other) const 
    {
        if (other.numerator_ == 0) 
        {
            throw std::invalid_argument("Cannot divide by zero");
        }
        return Fraction(numerator_ * other.denominator_, denominator_ * other.numerator_);
    }

    // Унарный минус
    Fraction operator-() const 
    {
        return Fraction(-numerator_, denominator_);
    }

    // Префиксный инкремент
    Fraction& operator++() 
    {
        numerator_ += denominator_;
        normalize();
        return *this;
    }

    // Постфиксный инкремент
    Fraction operator++(int) 
    {
        Fraction temp = *this;
        ++(*this); // Вызов префиксного инкремента
        return temp;
    }

    // Префиксный декремент
    Fraction& operator--() 
    {
        numerator_ -= denominator_;
        normalize();
        return *this;
    }

    // Постфиксный декремент
    Fraction operator--(int) 
    {
        Fraction temp = *this;
        --(*this); // Вызов префиксного декремента
        return temp;
    }

    // Функция для вывода дроби
    friend std::ostream& operator<<(std::ostream& os, const Fraction& fraction) 
    {
        os << fraction.numerator_ << "/" << fraction.denominator_;
        return os;
    }
};

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    int num1, denom1, num2, denom2;

    std::cout << "Введите числитель дроби 1: ";
    std::cin >> num1;
    std::cout << "Введите знаменатель дроби 1: ";
    std::cin >> denom1;

    std::cout << "Введите числитель дроби 2: ";
    std::cin >> num2;
    std::cout << "Введите знаменатель дроби 2: ";
    std::cin >> denom2;

    try 
    {
        Fraction f1(num1, denom1);
        Fraction f2(num2, denom2);

        std::cout << f1 << " + " << f2 << " = " << f1 + f2 << '\n';
        std::cout << f1 << " - " << f2 << " = " << f1 - f2 << '\n';
        std::cout << f1 << " * " << f2 << " = " << f1 * f2 << '\n';
        std::cout << f1 << " / " << f2 << " = " << f1 / f2 << '\n';

        std::cout << "++" << f1 << " = " << ++f1 << '\n'; // Префиксный инкремент
        std::cout << f1 << " после префиксного инкремента\n";

        std::cout << f1++ << " после постфиксного инкремента\n"; // Постфиксный инкремент
        std::cout << f1 << " после постфиксного инкремента\n";

        std::cout << "--" << f1 << " = " << --f1 << '\n'; // Префиксный декремент
        std::cout << f1 << " после префиксного декремента\n";

        std::cout << f1-- << " после постфиксного декремента\n"; // Постфиксный декремент
        std::cout << f1 << " после постфиксного декремента\n";

    }
    catch (const std::invalid_argument& e) 
    {
        std::cerr << e.what() << '\n';
    }

    return 0;
}