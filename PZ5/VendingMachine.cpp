#include "VendingMachine.h"

using namespace std;

VendingMachine::VendingMachine() : slotsCount(0), balance(0) {
    for (int i = 0; i < MAX_SLOTS; ++i) {
        slotCapacities[i] = 0;
        slotCounts[i] = 0;
        for (int j = 0; j < MAX_SNACKS_PER_SLOT; ++j) {
            names[i][j] = "";
            prices[i][j] = 0;
            calories[i][j] = 0;
        }
    }
}

VendingMachine::VendingMachine(int initialBalance) : VendingMachine() {
    if (initialBalance > 0) {
        balance = initialBalance;
    }
}

VendingMachine::~VendingMachine() {}

bool VendingMachine::addSlot(int capacity) {
    if (slotsCount >= MAX_SLOTS || capacity <= 0 || capacity > MAX_SNACKS_PER_SLOT) {
        return false;
    }
    slotCapacities[slotsCount] = capacity;
    slotCounts[slotsCount] = 0;
    slotsCount++;
    return true;
}

bool VendingMachine::addSnackToSlot(int slotIndex, const string& name, int price, int cal) {
    if (slotIndex < 0 || slotIndex >= slotsCount) return false;
    if (slotCounts[slotIndex] >= slotCapacities[slotIndex]) return false;
    if (price < 0 || cal < 0) return false;

    int idx = slotCounts[slotIndex];
    names[slotIndex][idx] = name;
    prices[slotIndex][idx] = price;
    calories[slotIndex][idx] = cal;
    slotCounts[slotIndex]++;
    return true;
}

bool VendingMachine::buyFromSlot(int slotIndex, int snackIndex) {
    if (slotIndex < 0 || slotIndex >= slotsCount) return false;
    if (snackIndex < 0 || snackIndex >= slotCounts[slotIndex]) return false;
    if (balance < prices[slotIndex][snackIndex]) return false;

    balance -= prices[slotIndex][snackIndex];

    for (int i = snackIndex; i < slotCounts[slotIndex] - 1; ++i) {
        names[slotIndex][i] = names[slotIndex][i + 1];
        prices[slotIndex][i] = prices[slotIndex][i + 1];
        calories[slotIndex][i] = calories[slotIndex][i + 1];
    }

    slotCounts[slotIndex]--;
    int last = slotCounts[slotIndex];
    names[slotIndex][last] = "";
    prices[slotIndex][last] = 0;
    calories[slotIndex][last] = 0;

    return true;
}

int VendingMachine::insertMoney(int amount) {
    if (amount > 0) {
        balance += amount;
    }
    return balance;
}

int VendingMachine::dispenseChange() {
    int change = balance;
    balance = 0;
    return change;
}

void VendingMachine::printStatus() const {
    cout << "=== Состояние автомата ===\n";
    cout << "Баланс: " << balance << " | Слотов: " << slotsCount
         << " | Пустых слотов: " << getEmptySlotsCount() << "\n";

    for (int i = 0; i < slotsCount; ++i) {
        cout << "Слот #" << i << " [" << slotCounts[i] << "/" << slotCapacities[i] << "]: ";
        if (slotCounts[i] == 0) {
            cout << "пусто";
        } else {
            for (int j = 0; j < slotCounts[i]; ++j) {
                cout << names[i][j] << " (" << prices[i][j] << " руб., "
                     << calories[i][j] << " ккал)";
                if (j < slotCounts[i] - 1) cout << ", ";
            }
        }
        cout << "\n";
    }
    cout << "==========================\n";
}

int VendingMachine::getEmptySlotsCount() const {
    int emptyCount = 0;
    for (int i = 0; i < slotsCount; ++i) {
        if (slotCounts[i] == 0) emptyCount++;
    }
    return emptyCount;
}

int VendingMachine::getSnackCountInSlot(int slotIndex) const {
    if (slotIndex < 0 || slotIndex >= slotsCount) return -1;
    return slotCounts[slotIndex];
}

int VendingMachine::getSlotsCount() const { return slotsCount; }
int VendingMachine::getBalance() const { return balance; }

int VendingMachine::getSlotCapacity(int slotIndex) const {
    if (slotIndex < 0 || slotIndex >= slotsCount) return -1;
    return slotCapacities[slotIndex];
}

string VendingMachine::getSnackName(int slotIndex, int snackIndex) const {
    if (slotIndex < 0 || slotIndex >= slotsCount ||
        snackIndex < 0 || snackIndex >= slotCounts[slotIndex]) {
        return "";
    }
    return names[slotIndex][snackIndex];
}

int VendingMachine::getSnackPrice(int slotIndex, int snackIndex) const {
    if (slotIndex < 0 || slotIndex >= slotsCount ||
        snackIndex < 0 || snackIndex >= slotCounts[slotIndex]) {
        return -1;
    }
    return prices[slotIndex][snackIndex];
}

int VendingMachine::getSnackCalories(int slotIndex, int snackIndex) const {
    if (slotIndex < 0 || slotIndex >= slotsCount ||
        snackIndex < 0 || snackIndex >= slotCounts[slotIndex]) {
        return -1;
    }
    return calories[slotIndex][snackIndex];
}

void VendingMachine::setBalance(int newBalance) {
    if (newBalance >= 0) balance = newBalance;
}

bool VendingMachine::setSlotCapacity(int slotIndex, int newCapacity) {
    if (slotIndex < 0 || slotIndex >= slotsCount) return false;
    if (newCapacity < slotCounts[slotIndex] || newCapacity > MAX_SNACKS_PER_SLOT) return false;
    slotCapacities[slotIndex] = newCapacity;
    return true;
}

bool VendingMachine::setSnack(int slotIndex, int snackIndex, const string& name, int price, int cal) {
    if (slotIndex < 0 || slotIndex >= slotsCount) return false;
    if (snackIndex < 0 || snackIndex >= slotCounts[slotIndex]) return false;
    if (price < 0 || cal < 0) return false;

    names[slotIndex][snackIndex] = name;
    prices[slotIndex][snackIndex] = price;
    calories[slotIndex][snackIndex] = cal;
    return true;
}

VendingMachine& VendingMachine::operator++() {
    if (slotsCount > 0 && slotCounts[0] < slotCapacities[0]) {
        addSnackToSlot(0, "Snack", 20, 100);
    }
    return *this;
}

VendingMachine VendingMachine::operator++(int) {
    VendingMachine temp(*this);
    ++(*this);
    return temp;
}

VendingMachine& VendingMachine::operator--() {
    if (slotsCount > 0 && slotCounts[0] > 0) {
        slotCounts[0]--;
        int last = slotCounts[0];
        names[0][last] = "";
        prices[0][last] = 0;
        calories[0][last] = 0;
    }
    return *this;
}

VendingMachine VendingMachine::operator--(int) {
    VendingMachine temp(*this);
    --(*this);
    return temp;
}