#include "IntegerArray.h"

int main() {
    cout << "=== ТЕСТИРОВАНИЕ КОНТЕЙНЕРА IntegerArray ===" << endl << endl;

    // 1. Создание и заполнение контейнера
    cout << "1. Создание контейнера и доступ по индексу:" << endl;
    IntegerArray arr(5);
    for (int i = 0; i < arr.getLength(); ++i)
        arr[i] = (i + 1) * 10;
    cout << "Исходный массив (длина " << arr.getLength() << "): " << arr << endl;

    // Создание из динамического массива
    int* dynBuffer = new int[3]{ 7, 14, 21 };
    IntegerArray fromDyn(dynBuffer, 3);
    delete[] dynBuffer;
    cout << "Из динамического массива: " << fromDyn << endl << endl;

    // 2. Проверка исключений bad_length при создании и изменении размера
    cout << "2. Проверка исключений bad_length:" << endl;
    try {
        IntegerArray invalid(-3);
    }
    catch (const bad_length& ex) {
        cout << "[Поймано] Создание с длиной -3 -> " << ex.what() << endl;
    }

    try {
        IntegerArray invalidCopy(nullptr, 5);
    }
    catch (const bad_length& ex) {
        cout << "[Поймано] Копирование nullptr с длиной 5 -> " << ex.what() << endl;
    }

    try {
        arr.resize(-1);
    }
    catch (const bad_length& ex) {
        cout << "[Поймано] resize(-1) -> " << ex.what() << endl;
    }

    try {
        arr.reallocate(-5);
    }
    catch (const bad_length& ex) {
        cout << "[Поймано] reallocate(-5) -> " << ex.what() << endl << endl;
    }

    // 3. Проверка исключений bad_range при обращении по индексу
    cout << "3. Проверка исключений bad_range:" << endl;
    try {
        cout << arr[-1] << endl;
    }
    catch (const bad_range& ex) {
        cout << "[Поймано] arr[-1] -> " << ex.what() << endl;
    }

    try {
        const IntegerArray& constRef = arr;
        cout << constRef[arr.getLength()] << endl;
    }
    catch (const bad_range& ex) {
        cout << "[Поймано] constRef[length] -> " << ex.what() << endl << endl;
    }

    // 4. Глубокое копирование и оператор присваивания
    cout << "4. Глубокое копирование и самоприсваивание:" << endl;
    IntegerArray copyArr(arr);
    copyArr[0] = 999;
    cout << "Оригинал arr: " << arr << " | Копия copyArr: " << copyArr << endl;

    copyArr = copyArr; // самоприсваивание
    copyArr = fromDyn;
    cout << "После copyArr = fromDyn: " << copyArr << endl << endl;

    // 5. Изменение размера (resize и reallocate)
    cout << "5. Изменение размера:" << endl;
    arr.resize(7);
    cout << "После resize(7) (с сохранением): " << arr << endl;
    arr.resize(4);
    cout << "После resize(4) (усечение): " << arr << endl;

    copyArr.reallocate(3);
    cout << "После reallocate(3) (без сохранения): " << copyArr << endl << endl;

    // 6. Вставка, удаление и пограничные случаи
    cout << "6. Вставка и удаление элементов:" << endl;
    arr.insertAtBeginning(5);
    arr.insertAtEnd(50);
    arr.insertBefore(25, 3);
    cout << "После вставок (начало, конец, индекс 3): " << arr << endl;

    arr.remove(3);
    arr.remove(0);
    arr.remove(arr.getLength() - 1);
    cout << "После удалений (середина, начало, конец): " << arr << endl;

    try {
        arr.insertBefore(100, arr.getLength() + 1);
    }
    catch (const bad_range& ex) {
        cout << "[Поймано] insertBefore вне границ -> " << ex.what() << endl;
    }

    try {
        arr.remove(arr.getLength());
    }
    catch (const bad_range& ex) {
        cout << "[Поймано] remove вне границ -> " << ex.what() << endl << endl;
    }

    // 7. Поиск по значению (перегруженные методы find)
    cout << "7. Поиск по значению:" << endl;
    arr.insertAtEnd(20);
    cout << "Массив: " << arr << endl;
    cout << "Индекс первого элемента 20: " << arr.find(20) << endl;
    cout << "Индекс элемента 20 начиная с индекса 2: " << arr.find(20, 2) << endl;
    cout << "Поиск отсутствующего элемента 777: " << arr.find(777) << endl;

    try {
        arr.find(20, -1);
    }
    catch (const bad_range& ex) {
        cout << "[Поймано] find с отрицательным стартом -> " << ex.what() << endl << endl;
    }

    // 8. Работа с пустым контейнером
    cout << "8. Пограничные случаи для пустого контейнера:" << endl;
    IntegerArray emptyArr;
    emptyArr.insertAtBeginning(42);
    cout << "После вставки в пустой контейнер: " << emptyArr << endl;
    emptyArr.remove(0);
    cout << "После удаления единственного элемента: " << emptyArr << endl;

    try {
        emptyArr.remove(0);
    }
    catch (const bad_range& ex) {
        cout << "[Поймано] Удаление из пустого контейнера -> " << ex.what() << endl;
    }

    arr.erase();
    cout << "После erase() исходный массив: " << arr << " (длина: " << arr.getLength() << ")" << endl;

    return 0;
}