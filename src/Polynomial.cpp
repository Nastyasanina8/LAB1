#include "mylib/Polynomial.h"
#include <iomanip>

namespace mylib {

    // ===== Конструкторы =====
    
    // Конструктор по умолчанию (многочлен 0*x^2 + 0*x + 0)
    Polynomial::Polynomial() : a(0), b(0), c(0) {}

    // Конструктор с параметрами
    Polynomial::Polynomial(double aVal, double bVal, double cVal) 
        : a(aVal), b(bVal), c(cVal) {}

    // ===== get и set методы =====
    
    double Polynomial::getA() const { return a; }
    double Polynomial::getB() const { return b; }
    double Polynomial::getC() const { return c; }
    
    void Polynomial::setA(double val) { a = val; }
    void Polynomial::setB(double val) { b = val; }
    void Polynomial::setC(double val) { c = val; }

    // ===== Публичные методы =====
    
    // Вычисление значения многочлена в точке x
    double Polynomial::valueAt(double x) const {
        return a*x*x + b*x + c;
    }

    // Нахождение корней квадратного уравнения ax^2 + bx + c = 0
    Roots Polynomial::findRoots() const {
        Roots result;
        
        // Проверка, что это действительно квадратное уравнение
        if (std::abs(a) < 1e-10) {  // a близко к нулю
            // Это линейное уравнение bx + c = 0
            if (std::abs(b) < 1e-10) {
                // 0*x + c = 0 - либо нет корней, либо бесконечно много
                result.hasRealRoots = false;
                result.root1 = result.root2 = 0;
            } else {
                // bx + c = 0 -> x = -c/b
                result.hasRealRoots = true;
                result.root1 = result.root2 = -c / b;
            }
            return result;
        }
        
        // Вычисляем дискриминант
        double discriminant = b*b - 4*a*c;
        
        if (discriminant < -1e-10) {  // отрицательный (с учётом погрешности)
            // Комплексные корни
            result.hasRealRoots = false;
            result.root1 = result.root2 = 0;
        } else if (std::abs(discriminant) < 1e-10) {  // дискриминант ≈ 0
            // Один корень (два одинаковых)
            result.hasRealRoots = true;
            result.root1 = result.root2 = -b / (2*a);
        } else {
            // Два различных корня
            result.hasRealRoots = true;
            double sqrtD = std::sqrt(discriminant);
            result.root1 = (-b + sqrtD) / (2*a);
            result.root2 = (-b - sqrtD) / (2*a);
        }
        
        return result;
    }

    // Нахождение производной: (ax^2 + bx + c)' = 2ax + b
    Polynomial Polynomial::derivative() const {
        return Polynomial(0, 2*a, b);  // производная - линейная функция
    }

    // Проверка, является ли многочлен квадратным (коэффициент a не равен 0)
    bool Polynomial::isQuadratic() const {
        return std::abs(a) > 1e-10;  // учитываем погрешность вычислений
    }

    // Строковое представление многочлена
    std::string Polynomial::toString() const {
        std::stringstream ss;
        
        // Обработка случая, когда все коэффициенты равны 0
        if (std::abs(a) < 1e-10 && std::abs(b) < 1e-10 && std::abs(c) < 1e-10) {
            return "0";
        }
        
        bool first = true;  // флаг первого члена
        
        // Член с x^2
        if (std::abs(a) > 1e-10) {
            if (a < 0) ss << "-";
            if (std::abs(a - 1) > 1e-10 && std::abs(a + 1) > 1e-10) {
                ss << std::abs(a);
            }
            ss << "x^2";
            first = false;
        }
        
        // Член с x
        if (std::abs(b) > 1e-10) {
            if (!first) {
                ss << (b > 0 ? " + " : " - ");
            } else if (b < 0) {
                ss << "-";
            }
            
            if (std::abs(b - 1) > 1e-10 && std::abs(b + 1) > 1e-10) {
                ss << std::abs(b);
            }
            ss << "x";
            first = false;
        }
        
        // Свободный член
        if (std::abs(c) > 1e-10) {
            if (!first) {
                ss << (c > 0 ? " + " : " - ");
            } else if (c < 0) {
                ss << "-";
            }
            ss << std::abs(c);
            first = false;
        }
        
        return ss.str();
    }

    // ===== Перегрузка операторов =====
    
    // Оператор сложения многочленов
    Polynomial Polynomial::operator+(const Polynomial& other) const {
        return Polynomial(a + other.a, b + other.b, c + other.c);
    }

    // Оператор сравнения
    bool Polynomial::operator==(const Polynomial& other) const {
        // Сравниваем с учётом погрешности вычислений
        return (std::abs(a - other.a) < 1e-10 &&
                std::abs(b - other.b) < 1e-10 &&
                std::abs(c - other.c) < 1e-10);
    }

    // Оператор вывода в поток (дружественная функция)
    std::ostream& operator<<(std::ostream& os, const Polynomial& p) {
        os << p.toString();
        return os;
    }

    // ===== Статический метод =====
    
    // Создание многочлена по корням: (x - r1)(x - r2) = x^2 - (r1+r2)x + r1*r2
    Polynomial Polynomial::fromRoots(double root1, double root2) {
        return Polynomial(1, -(root1 + root2), root1 * root2);
    }

    // ===== Метод вывода состояния =====
    
    void Polynomial::printState() const {
        std::cout << "Многочлен: " << toString() << std::endl;
        std::cout << "  Коэффициенты: a = " << a 
                  << ", b = " << b << ", c = " << c << std::endl;
        
        if (isQuadratic()) {
            std::cout << "  Это квадратный многочлен" << std::endl;
            
            Roots roots = findRoots();
            if (roots.hasRealRoots) {
                if (std::abs(roots.root1 - roots.root2) < 1e-10) {
                    std::cout << "  Один корень (кратности 2): x = " 
                              << roots.root1 << std::endl;
                } else {
                    std::cout << "  Корни: x1 = " << roots.root1 
                              << ", x2 = " << roots.root2 << std::endl;
                }
            } else {
                std::cout << "  Действительных корней нет (комплексные)" << std::endl;
            }
        } else if (std::abs(a) < 1e-10 && std::abs(b) > 1e-10) {
            std::cout << "  Это линейный многочлен" << std::endl;
            std::cout << "  Корень: x = " << -c/b << std::endl;
        } else if (std::abs(a) < 1e-10 && std::abs(b) < 1e-10) {
            std::cout << "  Это константа" << std::endl;
        }
    }

} // namespace mylib