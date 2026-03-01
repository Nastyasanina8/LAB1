#include "mylib/Polynomial.h"
#include <iostream>
#include <iomanip>

using namespace mylib;
using namespace std;

// Вспомогательная функция для вывода корней
void printRoots(const Roots& r) {
    if (r.hasRealRoots) {
        if (abs(r.root1 - r.root2) < 1e-10) {
            cout << "Корень x = " << fixed << setprecision(2) << r.root1;
        } else {
            cout << "Корни: x1 = " << fixed << setprecision(2) << r.root1 
                 << ", x2 = " << r.root2;
        }
        cout << endl;
    } else {
        cout << "Действительных корней нет" << endl;
    }
}

int main() {
    cout << "=== Демонстрация работы класса Polynomial ===\n\n";
    
    // 1. Создаём объекты разными конструкторами
    cout << "1. Создание объектов:\n";
    
    // Конструктор по умолчанию
    Polynomial p1;
    cout << "p1 (конструктор по умолчанию): " << p1 << endl;
    
    // Конструктор с параметрами
    Polynomial p2(2, -3, 1);  // 2x^2 - 3x + 1
    cout << "p2 (2x^2 - 3x + 1): " << p2 << endl;
    
    Polynomial p3(1, 2, 1);   // x^2 + 2x + 1
    cout << "p3 (x^2 + 2x + 1): " << p3 << endl;
    
    Polynomial p4(0, 2, -4);   // 2x - 4 (линейный)
    cout << "p4 (2x - 4): " << p4 << endl;
    
    cout << endl;
    
    // 2. Демонстрация get/set методов
    cout << "2. Демонстрация get/set методов:\n";
    cout << "p2: a = " << p2.getA() << ", b = " << p2.getB() << ", c = " << p2.getC() << endl;
    
    p2.setA(3);
    cout << "После setA(3): " << p2 << endl;
    p2.setB(5);
    cout << "После setB(5): " << p2 << endl;
    p2.setC(-2);
    cout << "После setC(-2): " << p2 << endl;
    
    // Возвращаем обратно для дальнейшей работы
    p2.setA(2);
    p2.setB(-3);
    p2.setC(1);
    cout << "Вернули обратно: " << p2 << endl;
    cout << endl;
    
    // 3. Демонстрация всех методов
    cout << "3. Демонстрация методов класса:\n";
    
    // valueAt(x)
    double x = 2.0;
    cout << "p2(" << x << ") = " << p2.valueAt(x) << endl;
    
    // findRoots()
    cout << "Корни p2: ";
    printRoots(p2.findRoots());
    
    // derivative()
    Polynomial p2_deriv = p2.derivative();
    cout << "Производная p2: " << p2_deriv << endl;
    
    // isQuadratic()
    cout << "p2 - квадратный? " << (p2.isQuadratic() ? "Да" : "Нет") << endl;
    cout << "p4 - квадратный? " << (p4.isQuadratic() ? "Да" : "Нет") << endl;
    
    // toString() уже используется в operator<<
    cout << "p3 в строковом виде: " << p3.toString() << endl;
    cout << endl;
    
    // 4. Демонстрация перегруженных операторов
    cout << "4. Перегруженные операторы:\n";
    
    // Оператор сложения
    Polynomial sum = p2 + p3;
    cout << "p2 + p3 = " << sum << endl;
    
    // Оператор сравнения
    cout << "p2 == p2? " << (p2 == p2 ? "Да" : "Нет") << endl;
    cout << "p2 == p3? " << (p2 == p3 ? "Да" : "Нет") << endl;
    
    // Оператор вывода (уже использовали)
    cout << "Вывод через operator<<: " << p3 << endl;
    cout << endl;
    
    // 5. Демонстрация статического метода
    cout << "5. Статический метод fromRoots:\n";
    
    Polynomial fromRoots1 = Polynomial::fromRoots(1, 2);   // (x-1)(x-2) = x^2 -3x +2
    cout << "Многочлен по корням (1, 2): " << fromRoots1 << endl;
    
    Polynomial fromRoots2 = Polynomial::fromRoots(-1, 3);  // (x+1)(x-3) = x^2 -2x -3
    cout << "Многочлен по корням (-1, 3): " << fromRoots2 << endl;
    
    // Проверка: подставляем корни
    cout << "Значение при x=1: " << fromRoots1.valueAt(1) << " (должно быть 0)" << endl;
    cout << "Значение при x=2: " << fromRoots1.valueAt(2) << " (должно быть 0)" << endl;
    cout << endl;
    
    // 6. Демонстрация метода вывода состояния
    cout << "6. Метод printState():\n";
    cout << "--- p2 ---\n";
    p2.printState();
    cout << "\n--- p3 ---\n";
    p3.printState();
    cout << "\n--- p4 ---\n";
    p4.printState();
    cout << "\n--- fromRoots1 ---\n";
    fromRoots1.printState();
    
    cout << "\n=== Программа завершена ===\n";
    return 0;
}