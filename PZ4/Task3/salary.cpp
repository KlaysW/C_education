#include <iostream>
#include "salary.h"

using namespace std;

void inputFixed(double* arr, int size) {
    cout << "Введите оклады " << size << " сотрудников на фиксированной ставке:\n";
    for (int i = 0; i < size; i++) {
        do {
            cout << "  Сотрудник " << i + 1 << ": ";
            cin >> arr[i];
            if (arr[i] < 0) cout << "  Ставка не может быть отрицательной!\n";
        } while (arr[i] < 0);
    }
}

void inputHourly(double* arr, int size) {
    cout << "Введите почасовую ставку и отработанные часы для почасовых сотрудников:\n";
    for (int i = 0; i < size; i++) {
        double rate, hours;
        do {
            cout << "  Сотрудник " << i + 1 << " (ставка часы): ";
            cin >> rate >> hours;
            if (rate < 0 || hours < 0) cout << "  Значения не могут быть отрицательными!\n";
        } while (rate < 0 || hours < 0);
        arr[i] = rate * hours;
    }
}

double sumArray(const double* arr, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum;
}

double minArray(const double* arr, int size) {
    double minVal = arr[0];
    for (int i = 1; i < size; i++)
        if (arr[i] < minVal) minVal = arr[i];
    return minVal;
}

int countAbove(const double* arr, int size, double threshold) {
    int count = 0;
    for (int i = 0; i < size; i++)
        if (arr[i] > threshold) count++;
    return count;
}

int countBelow(const double* arr, int size, double threshold) {
    int count = 0;
    for (int i = 0; i < size; i++)
        if (arr[i] < threshold) count++;
    return count;
}