#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int MAXLINE = 255;

// есть ли в строке хотя бы два одинаковых слова
bool hasDuplicateWords(const char* line) {
    char copy[MAXLINE];
    strcpy(copy, line);

    char* words[100];
    int wordCount = 0;

    // Разбиваем строку
    const char* delims = " \t\n\r.,!?;:-()\"";
    char* token = strtok(copy, delims);
    while (token != NULL) {
        words[wordCount++] = token;
        token = strtok(NULL, delims);
    }

    // Сравниваем каждое слово с последующими
    for (int i = 0; i < wordCount; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                return true;
            }
        }
    }
    return false;
}

// Подсчёт количества цифр в слове
int countDigits(const char* word) {
    int count = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        if (isdigit((unsigned char)word[i])) {
            count++;
        }
    }
    return count;
}

int main() {
    setlocale(LC_ALL, "Russian");

    // 1. Создаём файл F1 и записываем в него 10 строк
    FILE* f1 = fopen("F1.txt", "w");
    if (f1 == NULL) {
        perror("Ошибка создания F1.txt");
        return 1;
    }

    fputs("Первая строка текста без повторов\n", f1);
    fputs("Вторая строка где слово и слово повторяются\n", f1);
    fputs("Третья строка с номером 123 и кодом 45678\n", f1);
    fputs("Четвертая строка текст тут и текст там\n", f1);
    fputs("Пятая простая строка для примера\n", f1);
    fputs("Шестая строка год 2026 и месяц 12\n", f1);
    fputs("Седьмая строка снова повтор повтор слов\n", f1);
    fputs("Восьмая строка просто набор разных слов\n", f1);
    fputs("Девятая строка телефон 89001234567 для связи\n", f1);
    fputs("Десятая финальная строка файла F1\n", f1);

    fclose(f1);

    // 2. Открываем F1 для чтения и F2 для записи
    FILE* in = fopen("F1.txt", "r");
    FILE* out = fopen("F2.txt", "w");
    if (in == NULL || out == NULL) {
        perror("Ошибка открытия файлов");
        return 1;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, in) != NULL) {
        if (hasDuplicateWords(buf)) {
            fputs(buf, out); // Копируем подходящую строку в F2
        }
    }

    fclose(in);
    fclose(out);

    // Выводим содержимое F2 на экран для проверки
    cout << "Содержимое файла F2 (строки с повторяющимися словами):\n";
    out = fopen("F2.txt", "r");
    while (fgets(buf, MAXLINE, out) != NULL) {
        cout << buf;
    }
    fclose(out);

    // 3. Определяем номер слова с наибольшим количеством цифр (в файле F1)
    in = fopen("F1.txt", "r");
    int currentWordNum = 0;
    int maxDigits = 0;
    int bestWordNum = 0;
    char bestWord[MAXLINE] = "";

    const char* delims = " \t\n\r.,!?;:-()\"";
    while (fgets(buf, MAXLINE, in) != NULL) {
        char* token = strtok(buf, delims);
        while (token != NULL) {
            currentWordNum++;
            int digits = countDigits(token);
            if (digits > maxDigits) {
                maxDigits = digits;
                bestWordNum = currentWordNum;
                strcpy(bestWord, token);
            }
            token = strtok(NULL, delims);
        }
    }
    fclose(in);

    cout << "\nРезультат поиска слова с максимумом цифр:\n";
    if (maxDigits > 0) {
        cout << "Номер слова: " << bestWordNum
             << " (слово \"" << bestWord << "\", цифр: " << maxDigits << ")\n";
    } else {
        cout << "Слова с цифрами не найдены.\n";
    }

    return 0;
}
