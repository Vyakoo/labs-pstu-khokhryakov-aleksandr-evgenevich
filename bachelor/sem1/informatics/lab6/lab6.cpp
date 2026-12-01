#include <iostream>
#include <cstring>

using namespace std;

#define MAX_LEN 256
#define HEIGHT 9
#define WIDTH 80

void printBySineWave(const char* str) {
    char screen[HEIGHT][WIDTH + 1];
    int len = strlen(str);

    if (len > WIDTH) {
        len = WIDTH;
    }

    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < len; c++) {
            screen[r][c] = ' ';
        }
        screen[r][len] = '\0';
    }

    const int wave[] = {4, 2, 1, 0, 1, 2, 4, 6, 7, 8, 7, 6};
    const int period = sizeof(wave) / sizeof(wave[0]);


    for (int i = 0; i < len; i++) {
        int row = wave[i % period];
        screen[row][i] = str[i];
    }

    cout << "\nResult:\n\n";
    for (int r = 0; r < HEIGHT; r++) {
        cout << screen[r] << '\n';
    }
}

int main() {
    char s[MAX_LEN];

    cout << "Enter sentence (end with a dot):\n";
    cin.getline(s, MAX_LEN);

    int len = strlen(s);
    if (len == 0 || s[len - 1] != '.') {
        cout << "Error: string must not be empty and must end with a dot!\n";
        return 1;
    }

    printBySineWave(s);

    return 0;
}
