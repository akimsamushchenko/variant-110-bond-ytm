#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
using namespace std;

double nominal, coupon, years, price;
int freq;
double sumPrice, sumWeighted, sumSecond;
double ytm, currentYield, duration, convexity;

void oshibka(const char* s) {
    cout << "\nОшибка: " << s << "\n";
    exit(0);
}

double chislo(double a, double b) {
    double x;
    if (!(cin >> x)) oshibka("введено не число");
    if (x < a || x > b) oshibka("число вне допустимого диапазона");
    return x;
}

void payments(double x) {
    sumPrice = 0;
    sumWeighted = 0;
    sumSecond = 0;
    double prev = 0;
    for (int i = 1; prev < years; i++) {
        double t = (double)i / freq;
        if (t > years) t = years;
        double cash = coupon * (t - prev);
        if (t == years) cash += nominal;
        double val = cash * exp(-x * t);
        sumPrice += val;
        sumWeighted += t * val;
        sumSecond += t * (t + 1) * val;
        prev = t;
    }
}

void raschet() {
    double x = 0;
    payments(x);
    for (int i = 0; i < 80; i++) {
        if (fabs(sumPrice - price) <= 1e-12 * price) break;
        double d = sumWeighted / sumPrice;
        x += log(sumPrice / price) / d;
        payments(x);
    }
    ytm = 100.0 * expm1(x);
    currentYield = 100.0 * coupon / price;
    duration = sumWeighted / price;
    convexity = sumSecond * exp(-2.0 * x) / price;
}

int main() {
    system("chcp 65001 > nul");

    cout << "Номинал облигации (0.01 - 1e12): ";
    nominal = chislo(0.01, 1e12);

    cout << "Годовой купон (0 - 1e12): ";
    coupon = chislo(0, 1e12);

    cout << "Срок до погашения, лет (0.1 - 100): ";
    years = chislo(0.1, 100);

    cout << "Цена покупки (0.01 - 1e12): ";
    price = chislo(0.01, 1e12);

    cout << "Число выплат в год (целое 1 - 12): ";
    double f = chislo(1, 12);
    if (floor(f) != f) oshibka("число выплат в год должно быть целым");
    freq = (int)f;

    raschet();

    cout << fixed << setprecision(1);
    cout << "\nYTM (доходность к погашению): " << ytm << "%\n";
    cout << "Текущая доходность: " << currentYield << "%\n";
    cout << "Дюрация Маколея: " << duration << " лет\n";
    cout << "Выпуклость: " << convexity << "\n";
    return 0;
}
