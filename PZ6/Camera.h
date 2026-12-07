#pragma once
#include "Product.h"

class Camera : virtual public Product {
protected:
    int megapixels;
    int zoom;
public:
    Camera(const char* name, int price, int warranty, int megapixels, int zoom);
    void show();
    void takePhoto();
    void useZoom();
};