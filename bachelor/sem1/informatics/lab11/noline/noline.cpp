#include <iostream>
#include <cmath>

using namespace std;

// Исходная функция: x - 2 + sin(1 / x) = 0
double func(double x) {
    return x - 2.0 + sin(1.0 / x);
}

// Производная для метода Ньютона: 1 - cos(1 / x) / x^2
double deriv(double x) {
    return 1.0 - cos(1.0 / x) / (x * x);
}

// Выражение x = g(x) для простых итераций: x = 2 - sin(1 / x)
double next_x(double x) {
    return 2.0 - sin(1.0 / x);
}

// Метод дихотомии (половинного деления)
double bisection(double left, double right, double tol) {
    int step = 0;
    double mid = left;

    while ((right - left) > tol) {
        step++;
        mid = 0.5 * (left + right);
        cout << "Шаг " << step << ": [" << left << "; " << right << "], mid = " << mid
             << ", f(mid) = " << func(mid) << "\n";

        if (func(left) * func(mid) <= 0) {
            right = mid;
        } else {
            left = mid;
        }
    }
    return 0.5 * (left + right);
}

// Метод Ньютона
double newton_method(double x0, double tol) {
    int step = 0;
    double curr = x0;
    double next;

    do {
        step++;
        next = curr - func(curr) / deriv(curr);
        cout << "Шаг " << step << ": x = " << curr << ", f(x) = " << func(curr)
             << ", x_new = " << next << "\n";

        if (fabs(next - curr) <= tol) break;
        curr = next;
    } while (true);

    return next;
}

// Метод простой итерации
double simple_iter(double x0, double tol) {
    int step = 0;
    double curr = x0;
    double next;

    do {
        step++;
        next = next_x(curr);
        cout << "Шаг " << step << ": x = " << curr << ", g(x) = " << next << "\n";

        if (fabs(next - curr) <= tol) break;
        curr = next;
    } while (true);

    return next;
}

int main() {
    setlocale(LC_ALL, "Russian");
    const double eps = 1e-6;

    cout << "--- Метод половинного деления ---\n";
    double res1 = bisection(1.0, 2.0, eps);
    cout << "Найденный корень: " << res1 << "\n\n";

    cout << "--- Метод Ньютона ---\n";
    double res2 = newton_method(1.5, eps);
    cout << "Найденный корень: " << res2 << "\n\n";

    cout << "--- Метод простой итерации ---\n";
    double res3 = simple_iter(1.5, eps);
    cout << "Найденный корень: " << res3 << "\n\n";

    cout << "Контрольное значение: 1.3077\n";
    return 0;
}
