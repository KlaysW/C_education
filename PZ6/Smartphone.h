#pragma once
#include "Phone.h"
#include "Camera.h"

class Smartphone : public Phone, public Camera {
private:
    const char* os;
public:
    Smartphone(const char* name, int price, int warranty, double screen, int battery,
               int megapixels, int zoom, const char* os);
    void show();
};