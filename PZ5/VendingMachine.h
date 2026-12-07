#pragma once
#include <iostream>
#include <string>

using namespace std;

class VendingMachine {
private:
    static const int MAX_SLOTS = 10;
    static const int MAX_SNACKS_PER_SLOT = 10;

    int slotCapacities[MAX_SLOTS];
    int slotCounts[MAX_SLOTS];
    string names[MAX_SLOTS][MAX_SNACKS_PER_SLOT];
    int prices[MAX_SLOTS][MAX_SNACKS_PER_SLOT];
    int calories[MAX_SLOTS][MAX_SNACKS_PER_SLOT];

    int slotsCount;
    int balance;

public:
    VendingMachine();
    VendingMachine(int initialBalance);
    ~VendingMachine();

    bool addSlot(int capacity);
    bool addSnackToSlot(int slotIndex, const string& name, int price, int cal);
    bool buyFromSlot(int slotIndex, int snackIndex);
    int insertMoney(int amount);
    int dispenseChange();
    void printStatus() const;

    int getEmptySlotsCount() const;
    int getSnackCountInSlot(int slotIndex) const;
    int getSlotsCount() const;
    int getBalance() const;
    int getSlotCapacity(int slotIndex) const;
    string getSnackName(int slotIndex, int snackIndex) const;
    int getSnackPrice(int slotIndex, int snackIndex) const;
    int getSnackCalories(int slotIndex, int snackIndex) const;

    void setBalance(int newBalance);
    bool setSlotCapacity(int slotIndex, int newCapacity);
    bool setSnack(int slotIndex, int snackIndex, const string& name, int price, int cal);

    VendingMachine& operator++();
    VendingMachine operator++(int);
    VendingMachine& operator--();
    VendingMachine operator--(int);
};