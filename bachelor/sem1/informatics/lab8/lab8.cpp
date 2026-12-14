 /* 
 Работа с двоичными файлами, 
 организация ввода-вывода структурированной 
 информации и ее хранение на внешних носителях.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

struct Student {
    char fio[100];
    char birthDate[15];
    char address[150];
    float rating;
};

Student inputStudent() {
    Student s;
    cout << "ФИО: "; cin.getline(s.fio, 100);
    cout << "Дата рождения: "; cin.getline(s.birthDate, 15);
    cout << "Адрес: "; cin.getline(s.address, 150);
    cout << "Рейтинг: "; cin >> s.rating;
    cin.ignore(1000, '\n');
    return s;
}

// Формирование файла
void formFile(const char* fname) {
    FILE* fp = fopen(fname, "wb");
    if (!fp) { perror("Ошибка файла"); exit(1); }

    int n = 0;
    while (n < 5) {
        cout << "Количество студентов (минимум 5): ";
        cin >> n;
        cin.ignore(1000, '\n');
    }

    for (int i = 0; i < n; i++) {
        cout << "\nСтудент №" << i + 1 << ":\n";
        Student s = inputStudent();
        if (fwrite(&s, sizeof(Student), 1, fp) != 1) { perror("Ошибка записи"); exit(2); }
    }
    fclose(fp);
}

// Печать файла
void printFile(const char* fname) {
    FILE* fp = fopen(fname, "rb");
    if (!fp) { perror("Ошибка файла"); return; }

    Student s;
    int i = 1;
    cout << "\n--- Список ---\n";
    while (fread(&s, sizeof(Student), 1, fp) == 1)
        cout << i++ << ". " << s.fio << " | " << s.birthDate << " | " << s.address << " | " << s.rating << "\n";
    cout << "--------------\n\n";
    fclose(fp);
}

// Поиск совпадений даты рождения
int countDates(const char* fname, const char* date) {
    FILE* fp = fopen(fname, "rb");
    if (!fp) return 0;

    Student s;
    int cnt = 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1)
        if (strcmp(s.birthDate, date) == 0) cnt++;
    fclose(fp);
    return cnt;
}

// Удаление записей с одинаковой датой рождения
void deleteDuplicates(const char* fname) {
    FILE *fp = fopen(fname, "rb"), *tmp = fopen("tmp.dat", "wb");
    if (!fp || !tmp) { perror("Ошибка файла"); return; }

    Student s;
    while (fread(&s, sizeof(Student), 1, fp) == 1)
        if (countDates(fname, s.birthDate) == 1)
            fwrite(&s, sizeof(Student), 1, tmp);

    fclose(fp); fclose(tmp);
    remove(fname);
    rename("tmp.dat", fname);
}

// Добавление перед заданной фамилией
void insertBefore(const char* fname, const char* surname, Student newS) {
    FILE *fp = fopen(fname, "rb"), *tmp = fopen("tmp.dat", "wb");
    if (!fp || !tmp) { perror("Ошибка файла"); return; }

    Student s;
    bool added = false;
    int len = strlen(surname);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (!added && strncmp(s.fio, surname, len) == 0 && (s.fio[len] == ' ' || s.fio[len] == '\0')) {
            fwrite(&newS, sizeof(Student), 1, tmp);
            added = true;
        }
        fwrite(&s, sizeof(Student), 1, tmp);
    }

    fclose(fp); fclose(tmp);
    remove(fname);
    rename("tmp.dat", fname);
    cout << (added ? "Добавлено.\n" : "Фамилия не найдена.\n");
}

int main() {
    system("chcp 65001 > nul");
    const char* fname = "students.dat";

    formFile(fname);
    printFile(fname);

    deleteDuplicates(fname);
    cout << "После удаления совпадений по дате:\n";
    printFile(fname);

    char surname[50];
    cout << "Перед какой фамилией добавить: ";
    cin.getline(surname, 50);

    insertBefore(fname, surname, inputStudent());
    printFile(fname);

    return 0;
}
