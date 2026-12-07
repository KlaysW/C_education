#include <iostream>
#include "Array.h"

using namespace std;

void testTemplatesAndExceptions()
{
    cout << "=== Демонстрация шаблонного контейнера для разных типов ===\n";

    Array<double> doubleArr(3);
    doubleArr[0] = 1.5;
    doubleArr[1] = 2.7;
    doubleArr[2] = 3.9;
    doubleArr.insertAtEnd(4.2);
    cout << "Array<double>: " << doubleArr << "\n";

    Array<char> charArr(3);
    charArr[0] = 'A';
    charArr[1] = 'B';
    charArr[2] = 'C';
    charArr.insertAtBeginning('Z');
    cout << "Array<char>:   " << charArr << "\n";

    cout << "\n=== Проверка обработки исключений ===\n";
    try
    {
        Array<int> badArr(-5);
    }
    catch (const bad_length& e)
    {
        cout << "Поймано bad_length: " << e.what() << "\n";
    }

    try
    {
        cout << doubleArr[10] << "\n";
    }
    catch (const bad_range& e)
    {
        cout << "Поймано bad_range: " << e.what() << "\n";
    }
}

int main()
{
    setlocale(LC_ALL, "");
    testTemplatesAndExceptions();

    cout << "\n=== Интерактивная работа с Array<int> ===\n";
    int n = 0;
    Array<int> arr;

    while (true)
    {
        try
        {
            cout << "Введите начальный размер массива: ";
            cin >> n;
            arr.reallocate(n);
            break;
        }
        catch (const bad_length& e)
        {
            cout << e.what() << "\n";
        }
    }

    if (n > 0)
    {
        cout << "Введите " << n << " целых чисел через пробел: ";
        for (int i = 0; i < n; ++i)
            cin >> arr[i];
    }

    int choice = -1;
    while (choice != 0)
    {
        cout << "\nТекущий массив (размер " << arr.getLength() << "): " << arr << "\n"
             << "1. Изменить размер с сохранением (resize)\n"
             << "2. Изменить размер без сохранения (reallocate)\n"
             << "3. Вставить элемент по индексу\n"
             << "4. Вставить в начало / конец\n"
             << "5. Удалить элемент по индексу\n"
             << "6. Получить / изменить элемент по индексу\n"
             << "7. Поиск элемента по значению\n"
             << "8. Проверка глубокого копирования\n"
             << "0. Выход\n"
             << "Выбор: ";
        cin >> choice;

        try
        {
            if (choice == 1 || choice == 2)
            {
                int newLen;
                cout << "Введите новую длину: ";
                cin >> newLen;
                (choice == 1) ? arr.resize(newLen) : arr.reallocate(newLen);
            }
            else if (choice == 3)
            {
                int val, idx;
                cout << "Введите значение и индекс для вставки: ";
                cin >> val >> idx;
                arr.insertBefore(val, idx);
            }
            else if (choice == 4)
            {
                int val, pos;
                cout << "Введите значение и позицию (1 - начало, 2 - конец): ";
                cin >> val >> pos;
                (pos == 1) ? arr.insertAtBeginning(val) : arr.insertAtEnd(val);
            }
            else if (choice == 5)
            {
                int idx;
                cout << "Введите индекс удаляемого элемента: ";
                cin >> idx;
                arr.remove(idx);
            }
            else if (choice == 6)
            {
                int idx, val;
                cout << "Введите индекс: ";
                cin >> idx;
                cout << "Текущее значение: " << arr[idx] << ". Введите новое: ";
                cin >> val;
                arr[idx] = val;
            }
            else if (choice == 7)
            {
                int val;
                cout << "Введите значение для поиска: ";
                cin >> val;
                int found = arr.find(val);
                if (found != -1)
                    cout << "Элемент найден на индексе: " << found << "\n";
                else
                    cout << "Элемент не найден.\n";
            }
            else if (choice == 8)
            {
                Array<int> copyArr(arr);
                if (copyArr.getLength() > 0)
                    copyArr[0] += 100;
                cout << "Оригинал: " << arr << "\nКопия (+100 к [0]): " << copyArr << "\n";
            }
        }
        catch (const bad_range& e)
        {
            cout << e.what() << "\n";
        }
        catch (const bad_length& e)
        {
            cout << e.what() << "\n";
        }
    }

    return 0;
}