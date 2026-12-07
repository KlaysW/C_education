#pragma once
#include "Product.h"

class Phone : virtual public Product {
protected:
    double screen;
    int battery;
public:
    Phone(const char* name, int price, int warranty, double screen, int battery);
    void show();
    void call();
    void charge();
};