#include <iostream>
#include "nutrition.h"

using namespace std;

int main() {
    const int PLAN_SIZE = 5;
    int again;

    do {
        double plan[PLAN_SIZE];
        inputCalories(plan, PLAN_SIZE, "\nВведите калорийность 5 запланированных блюд:");

        int factCount;
        do {
            cout << "Введите фактическое количество блюд: ";
            cin >> factCount;
            if (factCount < 0) cout << "Количество не может быть отрицательным!\n";
        } while (factCount < 0);

        double* fact = (factCount > 0) ? new double[factCount] : nullptr;
        if (factCount > 0)
            inputCalories(fact, factCount, "Введите калорийность фактических блюд:");

        analyzeNutrition(sumCalories(plan, PLAN_SIZE), sumCalories(fact, factCount), factCount);
        delete[] fact;

        cout << "\nПовторить ввод? (1 - да, 0 - выход): ";
        cin >> again;
    } while (again != 0);

    return 0;
}