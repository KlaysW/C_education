#include <iostream>
#include "VendingMachine.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    VendingMachine vm;

    vm.addSlot(3);
    vm.addSnackToSlot(0, "Chips", 50, 250);
    vm.addSnackToSlot(0, "Nuts", 30, 150);

    vm.addSlot(2);
    vm.addSnackToSlot(1, "Chocolate", 60, 320);

    cout << "Начальный статус:\n";
    vm.printStatus();

    vm.insertMoney(70);
    if (vm.buyFromSlot(0, 0)) {
        cout << "Покупка прошла успешно.\n";
    } else {
        cout << "Покупка не удалась.\n";
    }
    int change = vm.dispenseChange();
    cout << "Сдача: " << change << "\n";

    cout << "Статус после покупки и сдачи:\n";
    vm.printStatus();

    vm++;
    cout << "После ++ (пополнение первого слота):\n";
    vm.printStatus();

    vm--;
    cout << "После -- (уменьшение в первом слоте):\n";
    vm.printStatus();

    return 0;
}