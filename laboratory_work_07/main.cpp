#include <iostream>
using namespace std;
long long fact(int n) {
    if (n<=1) {return 1; }
    else {return n* fact(n -1); }
}
summ_n(int x) {
    int sum = 0;
    if (x < 10) {
        return x;
    }
    else {
        return (x%10+(summ_n(x/10));
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    cout << 'Введите значение n:';
    int n; cin >> n;
    ///вызов функции fact
    cout << 'Факториал  заданного числа: ' << fact(n);
    /// подсчёт суммы цифр числа
    cout << 'Введите число X: ';
    int x; cin >> x;
    cout << 'Сумма цифр числа X: ' << summ_n(x) << endl;

}


int main() {

}
