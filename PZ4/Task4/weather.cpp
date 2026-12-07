#include <iostream>
#include "weather.h"

using namespace std;

void inputTemps(double* arr, int size) {
    cout << "Введите температуры за " << size << " дн. октября текущего года:\n";
    for (int i = 0; i < size; i++) {
        cout << "  День " << i + 1 << ": ";
        cin >> arr[i];
    }
}

double avgTemp(const double* arr, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return sum / size;
}

double minTemp(const double* arr, int size) {
    double minVal = arr[0];
    for (int i = 1; i < size; i++)
        if (arr[i] < minVal) minVal = arr[i];
    return minVal;
}

double maxTemp(const double* arr, int size) {
    double maxVal = arr[0];
    for (int i = 1; i < size; i++)
        if (arr[i] > maxVal) maxVal = arr[i];
    return maxVal;
}

int countBelowZero(const double* arr, int size) {
    int count = 0;
    for (int i = 0; i < size; i++)
        if (arr[i] < 0) count++;
    return count;
}

void analyzeWeather(const double* lastYear, int lastSize, const double* curYear, int curSize) {
    double avgLast = avgTemp(lastYear, lastSize), avgCur = avgTemp(curYear, curSize);
    double minLast = minTemp(lastYear, lastSize), minCur = minTemp(curYear, curSize);
    double maxLast = maxTemp(lastYear, lastSize), maxCur = maxTemp(curYear, curSize);
    double diff = (avgLast > avgCur) ? (avgLast - avgCur) : (avgCur - avgLast);

    cout << "\n--- АНАЛИЗ ПОГОДЫ ЗА ОКТЯБРЬ ---\n"
         << "Средняя температура: прошлый год = " << avgLast << " C, текущий год = " << avgCur << " C\n";

    if (avgLast > avgCur) cout << "1. Октябрь прошлого года был теплее.\n";
    else if (avgCur > avgLast) cout << "1. Октябрь текущего года был теплее.\n";
    else cout << "1. Средние температуры обоих месяцев равны.\n";

    if (diff > 5.0)
        cout << "2. ПРЕДУПРЕЖДЕНИЕ: высокий перепад средних температур (" << diff << " C)!\n";
    else
        cout << "2. Разница средних температур не превышает 5 C (" << diff << " C).\n";

    cout << "3. Максимум: прошлый год = " << maxLast << " C, текущий = " << maxCur << " C -> ";
    if (maxCur > maxLast) cout << "в этом году теплее пик.\n";
    else if (maxLast > maxCur) cout << "в прошлом году пик был выше.\n";
    else cout << "максимумы равны.\n";

    cout << "   Минимум:  прошлый год = " << minLast << " C, текущий = " << minCur << " C -> ";
    if (minCur < minLast) cout << "в этом году было холоднее.\n";
    else if (minLast < minCur) cout << "в прошлом году минимум был ниже.\n";
    else cout << "минимумы равны.\n";

    cout << "4. Дней ниже 0 C: прошлый год = " << countBelowZero(lastYear, lastSize)
         << ", текущий год = " << countBelowZero(curYear, curSize) << endl;
}