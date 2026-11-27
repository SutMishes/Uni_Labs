#include <iostream>
#include <cmath>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    double alpha, beta;
    cout << "Введите значение alpha: ";
    cin >> alpha;
    cout << "Введите значение beta: ";
    cin >> beta;

    double z1 = pow(cos(alpha) - cos(beta), 2) - pow(sin(alpha) - sin(beta), 2);
    double z2 = -4.0 * pow(sin((alpha - beta) / 2.0), 2) * cos(alpha + beta);

    cout << "z1 = " << z1 << endl;
    cout << "z2 = " << z2 << endl;

    return 0;
}
