#include <iostream>
#include "finance.h"

using namespace std;

int main() {
    const int MAND_COUNT = 7;
    double mandatory[MAND_COUNT] = { 5800, 6200, 4700, 10500, 5000, 3600, 23700 };
    int again;

    do {
        double income;
        do {
            cout << "\nВведите ежемесячный доход семьи: ";
            cin >> income;
            if (income < 0) cout << "Доход не может быть отрицательным!\n";
        } while (income < 0);

        int unpCount;
        do {
            cout << "Введите количество незапланированных трат (0 - если их нет): ";
            cin >> unpCount;
            if (unpCount < 0) cout << "Количество не может быть отрицательным!\n";
        } while (unpCount < 0);

        double* unplanned = (unpCount > 0) ? new double[unpCount] : nullptr;
        if (unpCount > 0) inputExpenses(unplanned, unpCount);

        analyzeFinance(income, mandatory, MAND_COUNT, unplanned, unpCount);
        delete[] unplanned;

        cout << "\nПовторить расчет? (1 - да, 0 - выход): ";
        cin >> again;
    } while (again != 0);

    return 0;
}