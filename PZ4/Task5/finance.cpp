#include <iostream>
#include "finance.h"

using namespace std;

void inputExpenses(double* arr, int size) {
    cout << "Введите сумму каждой незапланированной траты:\n";
    for (int i = 0; i < size; i++) {
        do {
            cout << "  Трата " << i + 1 << ": ";
            cin >> arr[i];
            if (arr[i] < 0) cout << "  Сумма не может быть отрицательной!\n";
        } while (arr[i] < 0);
    }
}

double sumExpenses(const double* arr, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum;
}

double avgExpenses(const double* arr, int size) {
    return (size > 0) ? sumExpenses(arr, size) / size : 0.0;
}

void analyzeFinance(double income, const double* mandatory, int mandCount, const double* unplanned, int unpCount) {
    double totalMand = sumExpenses(mandatory, mandCount);
    double totalUnp = sumExpenses(unplanned, unpCount);
    double avgMand = avgExpenses(mandatory, mandCount);
    double avgUnp = avgExpenses(unplanned, unpCount);
    double balance = income - (totalMand + totalUnp);
    double maxUnplannedFor10Pct = 0.9 * income - totalMand;

    cout << "\n--- ФИНАНСОВЫЙ ОТЧЕТ ---\n"
         << "1. Обязательные расходы: " << totalMand << " | Незапланированные: " << totalUnp << endl
         << "2. Средние обязательные: " << avgMand << " | Средние незапланированные: " << avgUnp << endl;

    if (totalUnp > totalMand) {
        if (avgUnp > avgMand)
            cout << "3. Средняя незапланированная трата превышает среднюю обязательную на "
                 << ((avgUnp - avgMand) / avgMand) * 100.0 << "%.\n";
        else
            cout << "3. Общие незапланированные расходы превысили обязательные, но их средняя сумма не превышает среднюю обязательную.\n";
    }

    cout << "4. Остаток на счету после всех расходов: " << balance << endl;

    if (maxUnplannedFor10Pct < 0)
        cout << "5. Даже при 0 незапланированных трат сохранить 10% дохода невозможно (обязательные траты выше 90% дохода).\n";
    else
        cout << "5. Чтобы осталось не менее 10% дохода (" << 0.1 * income
             << "), незапланированные расходы не должны превышать " << maxUnplannedFor10Pct << endl;
}