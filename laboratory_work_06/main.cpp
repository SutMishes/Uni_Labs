#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

double z1(double alpha, double beta) {
    return pow(cos(alpha) - cos(beta), 2) - pow(sin(alpha) - sin(beta), 2);
}

double z2(double alpha, double beta) {
    return -4.0 * pow(sin((alpha - beta) / 2.0), 2) * cos(alpha + beta);
}

vector<vector<double>> SmoothMatrix(const vector<vector<double>>& matr, int n) {
    vector<vector<double>> res(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            int count = 0;
            for (int k = i - 1; k <= i + 1; k++) {
                for (int m = j - 1; m <= j + 1; m++) {
                    if (k >= 0 && k < n && m >= 0 && m < n && !(k == i && m == j)) {
                        sum += matr[k][m];
                        count++;
                    }
                }
            }
            res[i][j] = sum / count;
        }
    }
    return res;
}

double SumBelowDiag(const vector<vector<double>>& matr, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i > j) {
                sum += abs(matr[i][j]);
            }
        }
    }
    return sum;
}

int main() {
    srand(time(0));

    ifstream fin("laba06.txt");
    if (!fin.is_open())
        return 1;
    ofstream fout("out_laba06.txt");
    if (!fout.is_open())
        return 2;

    string line;
    getline(fin, line);
    getline(fin, line);

    fout << "+=======+=======+=========+========+\n";
    fout << "I   A   I   B   I    Z1   I   Z2   I\n";
    fout << "+=======+=======+=========+========+\n";

    while (getline(fin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos)
            continue;
        istringstream ls(line);
        double alpha = 0.0, beta = 0.0;
        ls >> alpha >> beta;
        fout << fixed
             << "I " << setw(6) << setprecision(2) << alpha
             << " I " << setw(6) << beta
             << " I " << setw(6) << setprecision(4) << z1(alpha, beta)
             << " I " << setw(6) << z2(alpha, beta) << " I\n";
        fout << "+-------+-------+---------+--------+\n";
    }
    fin.close();
    fout.close();

    int N;
    cout << "Введите кол-во элементов в массиве (N <= 30):" << endl;
    cin >> N;
    if (N > 30) N = 30;
    else if (N < 1) N = 1;

    ofstream fin_2_gen("in_laba06_2.txt");
    if (!fin_2_gen.is_open())
        return 2;

    for (int i = 0; i < N; i++) {
        double val = -5.0 + (double)rand() / RAND_MAX * 10.0;
        if (rand() % 5 == 0) val = 0.0;
        fin_2_gen << fixed << setprecision(3) << val << ' ';
    }
    fin_2_gen.close();

    ifstream fin_2("in_laba06_2.txt");
    if (!fin_2.is_open())
        return 1;

    vector<double> mass(N);
    for (int i = 0; i < N; i++) {
        fin_2 >> mass[i];
    }
    fin_2.close();

    double maxAbsElem = mass[0];
    for (int i = 1; i < N; i++) {
        if (abs(mass[i]) > abs(maxAbsElem)) {
            maxAbsElem = mass[i];
        }
    }

    int firstPos = -1, secondPos = -1;
    for (int i = 0; i < N; i++) {
        if (mass[i] > 0.0) {
            if (firstPos == -1) {
                firstPos = i;
            } else {
                secondPos = i;
                break;
            }
        }
    }

    double sumBetween = 0.0;
    if (firstPos != -1 && secondPos != -1) {
        for (int i = firstPos + 1; i < secondPos; i++) {
            sumBetween += mass[i];
        }
    }

    vector<double> sortedMass = mass;
    int j = 0;
    for (int i = 0; i < N; i++) {
        if (abs(sortedMass[i]) > 0.00001) {
            sortedMass[j] = sortedMass[i];
            j++;
        }
    }
    for (int i = j; i < N; i++) {
        sortedMass[i] = 0.0;
    }

    ofstream fout_2("out_laba06_2.txt");
    if (!fout_2.is_open())
        return 2;

    fout_2 << "Исходный массив:\n";
    for (int i = 0; i < N; i++) {
        fout_2 << fixed << setprecision(3) << mass[i] << ' ';
    }
    fout_2 << "\nМаксимальный по модулю элемент: " << maxAbsElem << '\n';
    fout_2 << "Сумма между первым и вторым положительными элементами: " << sumBetween << '\n';
    fout_2 << "Преобразованный массив (нули в конце):\n";
    for (int i = 0; i < N; i++) {
        fout_2 << fixed << setprecision(3) << sortedMass[i] << ' ';
    }
    fout_2 << '\n';
    fout_2.close();

    int size = 10;
    ofstream fin_3_gen("in_laba06_3.txt");
    if (!fin_3_gen.is_open())
        return 2;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            double val = -10.0 + (double)rand() / RAND_MAX * 20.0;
            fin_3_gen << setw(9) << fixed << setprecision(4) << val;
        }
        fin_3_gen << '\n';
    }
    fin_3_gen.close();

    ifstream fin_3("in_laba06_3.txt");
    if (!fin_3.is_open())
        return 1;

    vector<vector<double>> matr(size, vector<double>(size));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fin_3 >> matr[i][j];
        }
    }
    fin_3.close();

    vector<vector<double>> smooth = SmoothMatrix(matr, size);
    double sumBelow = SumBelowDiag(smooth, size);

    ofstream fout_3("out_laba06_3.txt");
    if (!fout_3.is_open())
        return 2;

    fout_3 << "Исходная матрица 10x10:\n";
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fout_3 << setw(9) << fixed << setprecision(4) << matr[i][j];
        }
        fout_3 << '\n';
    }

    fout_3 << "\nСглаженная матрица 10x10:\n";
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fout_3 << setw(9) << fixed << setprecision(4) << smooth[i][j];
        }
        fout_3 << '\n';
    }

    fout_3 << "\nСумма модулей элементов ниже главной диагонали: " << fixed << setprecision(4) << sumBelow << '\n';
    fout_3.close();

    return 0;
}
