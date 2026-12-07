#include "Smartphone.h"

Smartphone::Smartphone(const char* name, int price, int warranty, double screen, int battery,
                       int megapixels, int zoom, const char* os)
    : Product(name, price, warranty),
      Phone(name, price, warranty, screen, battery),
      Camera(name, price, warranty, megapixels, zoom) {
    this->os = os;
}

void Smartphone::show() {
    cout << "Смартфон: " << name << endl;
    cout << "Цена: " << price << " руб., гарантия: " << warranty << " мес." << endl;
    cout << "Экран: " << screen << "\", батарея: " << battery << " мА*ч" << endl;
    cout << "Камера: " << megapixels << " Мп, зум: x" << zoom << endl;
    cout << "ОС: " << os << endl;
}