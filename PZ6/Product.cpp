#include "Product.h"

Product::Product(const char* name, int price, int warranty) {
    this->name = name;
    this->price = price;
    this->warranty = warranty;
}

Product::~Product() {}

const char* Product::getName() { return name; }

int Product::getPrice() { return price; }

void Product::showShort() {
    cout << name << " - " << price << " руб." << endl;
}