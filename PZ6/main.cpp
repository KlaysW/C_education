#include "Phone.h"
#include "Camera.h"
#include "Smartphone.h"

int main() {
    const int N = 6;
    Product* shop[N] = {
        new Phone("Nokia 3310", 4500, 12, 2.4, 1200),
        new Phone("Philips Xenium", 6900, 12, 2.8, 3100),
        new Camera("Canon EOS 250D", 54000, 24, 24, 3),
        new Camera("Sony Alpha A6000", 62000, 24, 24, 5),
        new Smartphone("Samsung Galaxy S23", 69900, 12, 6.1, 3900, 50, 3, "Android 14"),
        new Smartphone("iPhone 14", 74900, 12, 6.1, 3279, 12, 2, "iOS 17")
    };
    Product* cart[10];
    int cartCount = 0;
    int choice, num;

    do {
        cout << "\n===== МАГАЗИН ЭЛЕКТРОНИКИ =====" << endl;
        cout << "1 - Список товаров" << endl;
        cout << "2 - Характеристики товара" << endl;
        cout << "3 - Добавить товар в корзину" << endl;
        cout << "4 - Показать корзину" << endl;
        cout << "5 - Характеристики всех товаров" << endl;
        cout << "0 - Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        if (choice == 1) {
            for (int i = 0; i < N; i++) {
                cout << i + 1 << ". ";
                shop[i]->showShort();
            }
        }
        else if (choice == 2 || choice == 3) {
            cout << "Номер товара (1-" << N << "): ";
            cin >> num;
            if (num < 1 || num > N)
                cout << "Нет такого товара!" << endl;
            else if (choice == 2)
                shop[num - 1]->show();
            else if (cartCount == 10)
                cout << "Корзина заполнена!" << endl;
            else {
                cart[cartCount++] = shop[num - 1];
                cout << "Добавлено: " << shop[num - 1]->getName() << endl;
            }
        }
        else if (choice == 4) {
            int sum = 0;
            if (cartCount == 0)
                cout << "Корзина пуста." << endl;
            for (int i = 0; i < cartCount; i++) {
                cout << i + 1 << ". ";
                cart[i]->showShort();
                sum += cart[i]->getPrice();
            }
            if (cartCount > 0)
                cout << "Итого: " << sum << " руб." << endl;
        }
        else if (choice == 5) {
            for (int i = 0; i < N; i++) {
                shop[i]->show();
                cout << "--------------------" << endl;
            }
        }
        else if (choice != 0)
            cout << "Неверный пункт меню!" << endl;
    } while (choice != 0);

    for (int i = 0; i < N; i++)
        delete shop[i];
    return 0;
}