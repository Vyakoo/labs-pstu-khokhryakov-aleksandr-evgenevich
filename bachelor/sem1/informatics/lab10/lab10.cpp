#include <iostream>
#include <string>
#include <new>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Размер массива: ";
    cin >> n;
    if (n <= 0) {
        cout << "Ошибка: размер массива должен быть больше 0.\n";
        return 1;
    }
    cin.ignore();

    string* arr = new(nothrow) string[n];
    if (arr == nullptr) {
        cout << "Ошибка выделения памяти!\n";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        cout << i + 1 << ": ";
        getline(cin, arr[i]);
    }

    int pos;
    cout << "Номер новой строки (от 1 до " << n + 1 << "): ";
    cin >> pos;
    if (pos < 1 || pos > n + 1) {
        cout << "Ошибка: неверный номер позиции!\n";
        delete[] arr;
        return 1;
    }
    cin.ignore();

    string newStr;
    cout << "Новая строка: ";
    getline(cin, newStr);

    string* res = new(nothrow) string[n + 1];
    if (res == nullptr) {
        cout << "Ошибка выделения памяти!\n";
        delete[] arr;
        return 1;
    }

    for (int i = 0; i < pos - 1; i++) {
        res[i] = arr[i];
    }
    res[pos - 1] = newStr;
    for (int i = pos - 1; i < n; i++) {
        res[i + 1] = arr[i];
    }

    cout << "\nРезультат:\n";
    for (int i = 0; i < n + 1; i++) {
        cout << i + 1 << ": " << res[i] << "\n";
    }

    delete[] arr;
    delete[] res;

    return 0;
}
