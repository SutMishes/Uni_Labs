#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    double x, y;
    cout << "Задание 1. Введите значение аргумента x: ";
    cin >> x;

    if (x < -7) {
        y = 0;
    } else if (x >= -7 && x < -3) {
        y = x + 7;
    } else if (x >= -3 && x < -2) {
        y = 4;
    } else if (x >= -2 && x < 2) {
        y = x * x;
    } else if (x >= 2 && x < 4) {
        y = -2 * x + 8;
    } else {
        y = 0;
    }

    cout << "При x = " << x << " значение y = " << y << endl << endl;

    double px, py, R;
    cout << "Задание 2. Введите радиус R: ";
    cin >> R;
    cout << "Введите координаты точки X и Y: ";
    cin >> px >> py;

    bool topPart = (px * px + py * py <= R * R) && (py >= (px - 1) * (px - 1));
    bool bottomPart = (px <= 0) && (py <= 0) && (px * px + py * py <= R * R);

    if (topPart || bottomPart) {
        cout << "Попадает" << endl;
    } else {
        cout << "Не попадает" << endl;
    }

    return 0;
}
