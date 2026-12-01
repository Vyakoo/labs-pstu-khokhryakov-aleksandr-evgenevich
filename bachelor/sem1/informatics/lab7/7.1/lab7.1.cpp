#include <iostream>

using namespace std;

// Удаление чётных строк
void processArray(int** matrix, int& rows, int cols) {
    int newRows = 0;
    for (int i = 0; i < rows; i++) {
        if ((i + 1) % 2 != 0) {
            matrix[newRows] = matrix[i]; // Оставляем нечётную строку
            newRows++;
        } else {
            delete[] matrix[i]; // Удаляем чётную строку
        }
    }
    rows = newRows;
}

// Удаление элементов между первым и вторым нулём
void processArray(int* arr, int& size) {
    int first = -1, second = -1;

    // Ищем индексы первых двух нулей
    for (int i = 0; i < size; i++) {
        if (arr[i] == 0) {
            if (first == -1) first = i;
            else {
                second = i;
                break;
            }
        }
    }

    // Если оба нуля найдены, сдвигаем элементы влево
    if (first != -1 && second != -1) {
        int shift = second - first - 1;
        for (int i = second; i < size; i++) {
            arr[i - shift] = arr[i];
        }
        size -= shift;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int rows, cols;
    cout << "Строки и столбцы: ";
    cin >> rows >> cols;

    int** matrix = new int*[rows];
    cout << "Введите матрицу:\n";
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    processArray(matrix, rows, cols);

    cout << "\nРезультат (матрица):\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << "\n";
        delete[] matrix[i];
    }
    delete[] matrix;

    int n;
    cout << "\nРазмер массива: ";
    cin >> n;

    int* arr = new int[n];
    cout << "Введите массив:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    processArray(arr, n);

    cout << "\nРезультат (массив):\n";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";

    delete[] arr;

    return 0;
}
