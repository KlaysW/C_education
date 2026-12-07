#pragma once
#include <iostream>
using namespace std;

class Product {
protected:
    const char* name;
    int price;
    int warranty;
public:
    Product(const char* name, int price, int warranty);
    virtual ~Product();
    const char* getName();
    int getPrice();
    void showShort();
    virtual void show() = 0;
};