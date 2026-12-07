#include "Camera.h"

Camera::Camera(const char* name, int price, int warranty, int megapixels, int zoom)
    : Product(name, price, warranty) {
    this->megapixels = megapixels;
    this->zoom = zoom;
}

void Camera::show() {
    cout << "Фотоаппарат: " << name << endl;
    cout << "Цена: " << price << " руб., гарантия: " << warranty << " мес." << endl;
    cout << "Матрица: " << megapixels << " Мп, зум: x" << zoom << endl;
}

void Camera::takePhoto() { cout << name << ": снимок сделан (" << megapixels << " Мп)" << endl; }

void Camera::useZoom() { cout << name << ": приближение x" << zoom << endl; }