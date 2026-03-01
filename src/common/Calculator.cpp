#include "mylib/Calculator.h"
#include <stdexcept>  // Для исключений
#include <cmath>      // Для математических функций
#include <algorithm>  // Для std::sqrt

namespace mylib {

// Конструкторы

Calculator::Calculator() : memory(0.0) {}

Calculator::Calculator(double initialValue) : memory(initialValue) {}

// Основные операции

double Calculator::add(double a, double b) {

    return a + b;

}

double Calculator::subtract(double a, double b) {

    return a - b;

}

double Calculator::multiply(double a, double b) {

    return a * b;

}

double Calculator::divide(double a, double b) {

    if (b == 0.0) {

        throw std::runtime_error("Division by zero!");

    }

    return a / b;

}

// Работа с памятью

void Calculator::store(double value) {

    memory = value;

}

double Calculator::recall() const {

    return memory;

}

void Calculator::clear() {

    memory = 0.0;

}

// Статические методы

double Calculator::power(double base, double exponent) {

    return std::pow(base, exponent);

}

int Calculator::factorial(int n) {

    if (n < 0) return -1;  // Код ошибки

    if (n == 0) return 1;

    int result = 1;

    for (int i = 1; i <= n; ++i) {

        result *= i;

    }

    return result;

}

bool Calculator::isPrime(int number) {

    if (number <= 1) return false;

    if (number <= 3) return true;

    if (number % 2 == 0 || number % 3 == 0) return false;

    for (int i = 5; i * i <= number; i += 6) {

        if (number % i == 0 || number % (i + 2) == 0) {

            return false;

        }

    }

    return true;

}

double Calculator::getMemory() const {

    return memory;

}

} // namespace mylib