#include <iostream>
#include "weather.h"

using namespace std;

int main() {
    const int DAYS_IN_OCT = 31;
    double lastYear[DAYS_IN_OCT] = {
        12.5, 11.0, 9.8, 10.2, 8.5, 7.0, 6.4, 5.1, 4.0, 3.5,
        2.8, 1.5, 0.5, -0.5, -1.2, 0.8, 2.3, 4.1, 5.6, 6.0,
        4.8, 3.2, 1.9, 0.0, -1.8, -2.5, -1.0, 0.4, 1.7, 2.5, 3.0
    };
    int again;

    do {
        int days;
        do {
            cout << "\nВведите количество анализируемых дней октября (1 - 31): ";
            cin >> days;
            if (days < 1 || days > DAYS_IN_OCT)
                cout << "Ошибка: число дней должно быть от 1 до 31!\n";
        } while (days < 1 || days > DAYS_IN_OCT);

        double* curYear = new double[days];
        inputTemps(curYear, days);
        analyzeWeather(lastYear, DAYS_IN_OCT, curYear, days);
        delete[] curYear;

        cout << "\nПовторить анализ? (1 - да, 0 - выход): ";
        cin >> again;
    } while (again != 0);

    return 0;
}