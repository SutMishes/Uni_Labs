#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");
    srand(time(0));

    double xStart, xEnd, dx;
    cout << "=== Задание 1 ===" << endl;
    cout << "Введите Xнач, Xкон и шаг dx: ";
    cin >> xStart >> xEnd >> dx;

    cout << "\nТаблица значений функции:" << endl;
    cout << "+----------+----------+" << endl;
    cout << "|    X     |    Y     |" << endl;
    cout << "+----------+----------+" << endl;

    for (double x = xStart; x <= xEnd + dx / 2.0; x += dx) {
        double y;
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
        cout << "| " << setw(8) << fixed << setprecision(2) << x
             << " | " << setw(8) << setprecision(3) << y << " |" << endl;
    }
    cout << "+----------+----------+" << endl << endl;

    double R;
    cout << "=== Задание 2 ===" << endl;
    cout << "Введите радиус мишени R: ";
    cin >> R;

    for (int i = 1; i <= 10; i++) {
        double px = -R + (double)rand() / RAND_MAX * (2.0 * R);
        double py = -R + (double)rand() / RAND_MAX * (2.0 * R);

        bool topPart = (px * px + py * py <= R * R) && (py >= (px - 1) * (px - 1));
        bool bottomPart = (px <= 0) && (py <= 0) && (px * px + py * py <= R * R);

        cout << "Выстрел " << setw(2) << i << " (" << fixed << setprecision(2) << px << "; " << py << "): ";
        if (topPart || bottomPart) {
            cout << "Попадает" << endl;
        } else {
            cout << "Не попадает" << endl;
        }
    }
    cout << endl;

    double xBeg, xFin, step, eps;
    cout << "=== Задание 3 (arctg(x), |x| <= 1) ===" << endl;
    cout << "Введите Xнач, Xкон, шаг dx и точность eps: ";
    cin >> xBeg >> xFin >> step >> eps;

    cout << "\nТаблица значений ряда Тейлора для arctg(x):" << endl;
    cout << "+----------+------------+------------+" << endl;
    cout << "|    X     |  arctg(x)  | Членов ряда|" << endl;
    cout << "+----------+------------+------------+" << endl;

    double x = xBeg;
    while (x <= xFin + step / 2.0) {
        if (abs(x) <= 1.0) {
            double term = x;
            double sum = 0.0;
            int n = 0;

            do {
                sum += term;
                term = -term * x * x * (2 * n + 1) / (2 * n + 3);
                n++;
            } while (abs(term) >= eps);

            cout << "| " << setw(8) << fixed << setprecision(3) << x
                 << " | " << setw(10) << setprecision(6) << sum
                 << " | " << setw(10) << n << " |" << endl;
        } else {
            cout << "| " << setw(8) << fixed << setprecision(3) << x
                 << " | Вне ОДЗ    |     -      |" << endl;
        }
        x += step;
    }
    cout << "+----------+------------+------------+" << endl;

    return 0;
}
