#include "Phone.h"

Phone::Phone(const char* name, int price, int warranty, double screen, int battery)
    : Product(name, price, warranty) {
    this->screen = screen;
    this->battery = battery;
}

void Phone::show() {
    cout << "Телефон: " << name << endl;
    cout << "Цена: " << price << " руб., гарантия: " << warranty << " мес." << endl;
    cout << "Экран: " << screen << "\", батарея: " << battery << " мА*ч" << endl;
}

void Phone::call() { cout << name << ": идёт вызов..." << endl; }

void Phone::charge() { cout << name << ": зарядка " << battery << " мА*ч" << endl; }