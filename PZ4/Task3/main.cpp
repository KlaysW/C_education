#include <iostream>
#include "salary.h"

using namespace std;

int main() {
    const int FIXED_COUNT = 15;
    int again;

    do {
        double fixed[FIXED_COUNT];
        inputFixed(fixed, FIXED_COUNT);

        int hourlyCount;
        do {
            cout << "Введите количество сотрудников на почасовой оплате: ";
            cin >> hourlyCount;
            if (hourlyCount < 0) cout << "Количество не может быть отрицательным!\n";
        } while (hourlyCount < 0);

        double* hourly = (hourlyCount > 0) ? new double[hourlyCount] : nullptr;
        if (hourlyCount > 0) inputHourly(hourly, hourlyCount);

        double totalFixed = sumArray(fixed, FIXED_COUNT);
        double totalHourly = sumArray(hourly, hourlyCount);
        double totalFund = totalFixed + totalHourly;
        double avgSalary = totalFund / (FIXED_COUNT + hourlyCount);
        double minFixed = minArray(fixed, FIXED_COUNT);

        cout << "\n--- ОТЧЕТ ПО ЗАРПЛАТАМ ---\n"
             << "1. Общий фонд заработной платы: " << totalFund << endl;

        if (totalFixed > totalHourly)
            cout << "2. Больший бюджет потребовала фиксированная оплата: " << totalFixed << endl;
        else if (totalHourly > totalFixed)
            cout << "2. Больший бюджет потребовала почасовая оплата: " << totalHourly << endl;
        else
            cout << "2. Бюджеты обоих типов оплаты равны: " << totalFixed << endl;

        cout << "3. Сотрудников с зарплатой выше средней (" << avgSalary << "): "
             << countAbove(fixed, FIXED_COUNT, avgSalary) + countAbove(hourly, hourlyCount, avgSalary) << endl
             << "4. Почасовых сотрудников с зарплатой ниже мин. фиксированной ставки (" << minFixed << "): "
             << countBelow(hourly, hourlyCount, minFixed) << endl;

        delete[] hourly;

        cout << "\nПовторить расчет? (1 - да, 0 - выход): ";
        cin >> again;
    } while (again != 0);

    return 0;
}