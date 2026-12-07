#include <iostream>
#include "nutrition.h"

using namespace std;

void inputCalories(double* arr, int size, const char* title) {
    cout << title << endl;
    for (int i = 0; i < size; i++) {
        do {
            cout << "  Блюдо " << i + 1 << " (ккал): ";
            cin >> arr[i];
            if (arr[i] < 0) cout << "  Калорийность не может быть отрицательной!\n";
        } while (arr[i] < 0);
    }
}

double sumCalories(const double* arr, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum;
}

void analyzeNutrition(double planSum, double factSum, int factCount) {
    cout << "\n--- РЕЗУЛЬТАТЫ АНАЛИЗА ---\n"
         << "План: " << planSum << " ккал | Факт: " << factSum << " ккал\n";

    if (factSum == planSum)
        cout << "1. Вы попали точно в план потребления калорий.\n";
    else if (factSum > planSum)
        cout << "1. Вы не попали в план: превышение на " << factSum - planSum << " ккал.\n";
    else
        cout << "1. Вы не попали в план: недобор " << planSum - factSum << " ккал.\n";

    if (planSum > 0) {
        if (factSum <= planSum / 2.0)
            cout << "2. ВНИМАНИЕ: фактическое потребление в 2 или более раза МЕНЬШЕ планируемого!\n";
        else if (factSum >= planSum * 2.0)
            cout << "2. ВНИМАНИЕ: фактическое потребление в 2 или более раза БОЛЬШЕ планируемого!\n";
    }

    if (factCount <= 2)
        cout << "3. ПРЕДУПРЕЖДЕНИЕ: количество приемов пищи не превышает 2!\n";
}