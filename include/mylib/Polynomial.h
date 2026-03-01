#pragma once  // Защита от повторного включения

#include <iostream>
#include <cmath>    // для sqrt()
#include <string>
#include <sstream>  // для stringstream
#include <vector>

namespace mylib {

    // Структура для хранения корней (для метода findRoots)
    struct Roots {
        double root1;
        double root2;
        bool hasRealRoots;  // true - корни действительные, false - комплексные
    };

    class Polynomial {
    private:
        // 1.1 Приватные поля (коэффициенты ax^2 + bx + c)
        double a;
        double b;
        double c;

    public:
        // 1.2 Конструкторы
        Polynomial();                               // по умолчанию (все нули)
        Polynomial(double aVal, double bVal, double cVal);  // с параметрами

        // 1.3 get и set методы
        double getA() const;
        double getB() const;
        double getC() const;
        
        void setA(double val);
        void setB(double val);
        void setC(double val);

        // 1.4 Публичные методы (5-6 штук)
        double valueAt(double x) const;              // значение многочлена в точке x
        Roots findRoots() const;                      // нахождение корней
        Polynomial derivative() const;                 // производная
        bool isQuadratic() const;                      // проверка, является ли квадратным (a != 0)
        std::string toString() const;                  // строковое представление

        // 1.5 Перегрузка операторов (2-3 штуки)
        Polynomial operator+(const Polynomial& other) const;  // сложение многочленов
        bool operator==(const Polynomial& other) const;       // сравнение
        friend std::ostream& operator<<(std::ostream& os, const Polynomial& p);  // вывод

        // 1.6 Статический метод
        static Polynomial fromRoots(double root1, double root2);  // создание многочлена по корням

        // 1.7 Метод для вывода состояния
        void printState() const;
    };

} // namespace mylib