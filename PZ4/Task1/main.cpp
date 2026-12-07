#include <iostream>
#include "calc.h"

using namespace std;

int main() {
    int choice;
    do {
        cout << "\n--- КАЛЬКУЛЯТОР ---\n"
             << "Математические операции:\n"
             << "1. Сложение (+)       2. Вычитание (-)\n"
             << "3. Умножение (*)      4. Деление (/)\n"
             << "5. Остаток (%)        6. Степень (рекурсия)\n"
             << "7. Факториал (рекурсия)\n"
             << "Битовые операции (для целых чисел):\n"
             << "8. И (&)              9. ИЛИ (|)\n"
             << "10. Искл. ИЛИ (^)     11. НЕ (~)\n"
             << "12. Сдвиг влево (<<)  13. Сдвиг вправо (>>)\n"
             << "0. Выход\nВыберите операцию: ";
        cin >> choice;

        switch (choice) {
            case 0:
                break;
            case 1: case 2: case 3: case 4: {
                double a, b;
                cout << "Введите два числа: ";
                cin >> a >> b;
                switch (choice) {
                    case 1: cout << "Результат: " << add(a, b) << endl; break;
                    case 2: cout << "Результат: " << sub(a, b) << endl; break;
                    case 3: cout << "Результат: " << mul(a, b) << endl; break;
                    case 4:
                        if (b == 0) cout << "Ошибка: деление на ноль!\n";
                        else cout << "Результат: " << divide(a, b) << endl;
                        break;
                }
                break;
            }
            case 6: {
                double base;
                int exp;
                cout << "Введите основание и целую степень: ";
                cin >> base >> exp;
                if (base == 0 && exp < 0) cout << "Ошибка: деление на ноль!\n";
                else cout << "Результат: " << power(base, exp) << endl;
                break;
            }
            case 7: {
                int n;
                cout << "Введите неотрицательное целое число: ";
                cin >> n;
                if (n < 0) cout << "Ошибка: число должно быть >= 0!\n";
                else cout << "Результат: " << factorial(n) << endl;
                break;
            }
            case 11: {
                int a;
                cout << "Введите целое число: ";
                cin >> a;
                cout << "Результат: " << bitNot(a) << endl;
                break;
            }
            case 5: case 8: case 9: case 10: case 12: case 13: {
                int a, b;
                cout << "Введите два целых числа: ";
                cin >> a >> b;
                switch (choice) {
                    case 5:
                        if (b == 0) cout << "Ошибка: деление на ноль!\n";
                        else cout << "Результат: " << mod(a, b) << endl;
                        break;
                    case 8: cout << "Результат: " << bitAnd(a, b) << endl; break;
                    case 9: cout << "Результат: " << bitOr(a, b) << endl; break;
                    case 10: cout << "Результат: " << bitXor(a, b) << endl; break;
                    case 12:
                        if (b < 0) cout << "Ошибка: сдвиг должен быть >= 0!\n";
                        else cout << "Результат: " << shiftLeft(a, b) << endl;
                        break;
                    case 13:
                        if (b < 0) cout << "Ошибка: сдвиг должен быть >= 0!\n";
                        else cout << "Результат: " << shiftRight(a, b) << endl;
                        break;
                }
                break;
            }
            default:
                cout << "Неверный пункт меню!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}