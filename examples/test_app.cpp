#include "mylib/MyLibrary.h"
#include <iostream>
#include <iomanip>

int main() {

    using namespace mylib;

    std::cout << "=== Тестирование библиотеки MyLibrary ===\n" << std::endl;

    // 1. Создание объектов

    Calculator calc1;
    Calculator calc2(100.0);

    std::cout << "1. Создание объектов:" << std::endl;
    std::cout << "   calc1.getMemory() = " << calc1.getMemory() << std::endl;
    std::cout << "   calc2.getMemory() = " << calc2.getMemory() << std::endl;

   
    // 2. Основные операции

    std::cout << "\n2. Основные операции:" << std::endl;
    std::cout << "   15 + 7  = " << calc1.add(15, 7) << std::endl;
    std::cout << "   15 - 7  = " << calc1.subtract(15, 7) << std::endl;
    std::cout << "   15 * 7  = " << calc1.multiply(15, 7) << std::endl;

   

    try {

        std::cout << "   15 / 7  = " << calc1.divide(15, 7) << std::endl;

        std::cout << "   15 / 0  = ";

        std::cout << calc1.divide(15, 0) << std::endl;

    } catch (const std::exception& e) {


        std::cout << "Ошибка: " << e.what() << std::endl;

    }

   

    // 3. Работа с памятью

    std::cout << "\n3. Работа с памятью:" << std::endl;
    calc1.store(42.5);
    std::cout << "   calc1.recall() = " << calc1.recall() << std::endl;
    calc1.clear();
    std::cout << "   После clear() = " << calc1.recall() << std::endl;

    // 4. Статические методы

    std::cout << "\n4. Статические методы:" << std::endl;
    std::cout << "   2^10 = " << Calculator::power(2, 10) << std::endl;
    std::cout << "   5!   = " << Calculator::factorial(5) << std::endl;


    std::cout << "   Простые числа: ";
    for (int i = 1; i <= 20; i++) {
        if (Calculator::isPrime(i)) {
            std::cout << i << " ";
        }
    }
    std::cout << std::endl;

    // 5. Использование второго калькулятора

    std::cout << "\n5. Второй калькулятор:" << std::endl;
    calc2.store(calc2.recall() + 50);
    std::cout << "   calc2.getMemory() = " << calc2.getMemory() << std::endl;
    std::cout << "\n=== Тестирование завершено ===" << std::endl;
    return 0;
}
