#include <iostream>
#include <string>
#include <cstring>


using namespace std;

// Узел стека
struct StackNode {
    int data;
    StackNode* next;
};

bool isEmpty(StackNode* top) {
    return top == nullptr;
}

// Добавление на вершину
void push(StackNode*& top, int val) {
    StackNode* newNode = new StackNode;
    newNode->data = val;
    newNode->next = top;
    top = newNode;
}

// Удаление с вершины
int pop(StackNode*& top) {
    if (isEmpty(top)) return -1;
    StackNode* temp = top;
    int val = temp->data;
    top = top->next;
    delete temp;
    return val;
}

// Просмотр вершины
int peek(StackNode* top) {
    if (isEmpty(top)) return -1;
    return top->data;
}

// Удаление (очистка) стека
void clearStack(StackNode*& top) {
    while (!isEmpty(top)) {
        pop(top);
    }
}

// Вывод стека в консоль (от вершины к дну)
void printStack(StackNode* top, const string& msg) {
    cout << msg << ": ";
    if (isEmpty(top)) {
        cout << "[Стек пуст]\n";
        return;
    }

    StackNode* curr = top;
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->next != nullptr) cout << " -> ";
        curr = curr->next;
    }
    cout << " (дно)\n";
}

// Вспомогательная функция: подсчёт количества элементов
int getSize(StackNode* top) {
    int count = 0;
    StackNode* curr = top;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

// Добавление в начало (на вершину стека, индекс 0)
void pushTop(StackNode*& top, int val) {
    push(top, val);
}

// Добавление в конец (на дно стека)
void pushBottom(StackNode*& top, int val) {
    StackNode* temp = nullptr;
    while (!isEmpty(top)) {
        push(temp, pop(top));
    }
    push(top, val);
    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// Вставка по заданному индексу
void insertAtStack(StackNode*& top, int index, int val) {
    if (index <= 0 || isEmpty(top)) {
        push(top, val);
        return;
    }

    StackNode* temp = nullptr;
    for (int i = 0; i < index && !isEmpty(top); ++i) {
        push(temp, pop(top));
    }

    push(top, val);

    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// Вставка после заданного элемента
void insertAfterStack(StackNode*& top, int target, int val) {
    StackNode* temp = nullptr;
    bool found = false;

    while (!isEmpty(top)) {
        int currVal = pop(top);
        push(temp, currVal);
        if (currVal == target) {
            found = true;
            break;
        }
    }

    if (found) {
        push(top, val);
    }

    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// Вставка перед заданным элементом 
void insertBeforeStack(StackNode*& top, int target, int val) {
    StackNode* temp = nullptr;
    bool found = false;

    while (!isEmpty(top)) {
        if (peek(top) == target) {
            found = true;
            break;
        }
        push(temp, pop(top));
    }

    if (found) {
        push(top, val);
    }

    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// Удалить K элементов, начиная с заданного индекса
void removeKAtStack(StackNode*& top, int index, int k) {
    if (isEmpty(top) || k <= 0 || index < 0) return;

    StackNode* temp = nullptr;
    for (int i = 0; i < index && !isEmpty(top); ++i) {
        push(temp, pop(top));
    }

    for (int i = 0; i < k && !isEmpty(top); ++i) {
        pop(top);
    }

    while (!isEmpty(temp)) {
        push(top, pop(temp));
    }
}

// Добавить K элементов, начиная с заданного индекса
void insertKAtStack(StackNode*& top, int index, int k, int startVal) {
    for (int i = 0; i < k; ++i) {
        insertAtStack(top, index + i, startVal + i);
    }
}

// Сортировка методом вставки по возрастанию 
void insertionSortStack(StackNode*& top) {
    cout << "--------------------------Сортировка по шагам----------------------------" << endl;
    StackNode* sorted = nullptr;

    while (!isEmpty(top)) {
        int curr = pop(top);

        // Перекладываем из sorted элементы, которые меньше curr,
        // чтобы на вершине sorted всегда оставались наименьшие элементы
        while (!isEmpty(sorted) && peek(sorted) < curr) {
            push(top, pop(sorted));
        }

        push(sorted, curr);

        // Вывод стека sorted на текущем шаге
        for (StackNode* t = sorted; t != nullptr; t = t->next) cout << t->data << " ";
        cout << "\n";
    }

    top = sorted;
}


// Удвоение элементов стека
void duplicateStack(StackNode*& top) {
    StackNode* temp = nullptr;
    while (!isEmpty(top)) {
        push(temp, pop(top));
    }
    while (!isEmpty(temp)) {
        int val = pop(temp);
        push(top, val);
        push(top, val);
    }
}

struct StrDStackNode {
    char* key;
    StrDStackNode* prev;
    StrDStackNode* next;
};

bool isEmptyStrDS(StrDStackNode* top) {
    return top == nullptr;
}

// Добавление на вершину стека
void pushStrDS(StrDStackNode*& top, const char* str) {
    StrDStackNode* newNode = new StrDStackNode;
    newNode->key = new char[strlen(str) + 1];
    strcpy(newNode->key, str);
    newNode->prev = nullptr;
    newNode->next = top;

    if (top != nullptr) {
        top->prev = newNode;
    }
    top = newNode;
}

// Извлечение с вершины стека 
char* popStrDS(StrDStackNode*& top) {
    if (isEmptyStrDS(top)) return nullptr;

    StrDStackNode* temp = top;
    char* val = temp->key;
    top = top->next;

    if (top != nullptr) {
        top->prev = nullptr;
    }

    delete temp;
    return val;
}

// Формирование стека
void pushBottomStrDS(StrDStackNode*& top, const char* str) {
    StrDStackNode* temp = nullptr;
    while (!isEmptyStrDS(top)) {
        char* val = popStrDS(top);
        pushStrDS(temp, val);
        delete[] val;
    }

    pushStrDS(top, str);

    while (!isEmptyStrDS(temp)) {
        char* val = popStrDS(temp);
        pushStrDS(top, val);
        delete[] val;
    }
}

// Вывод стека в консоль
void printStrDStack(StrDStackNode* top, const string& msg) {
    cout << msg << ": ";
    if (isEmptyStrDS(top)) {
        cout << "[Стек пуст]\n";
        return;
    }

    StrDStackNode* curr = top;
    while (curr != nullptr) {
        cout << "\"" << curr->key << "\"";
        if (curr->next != nullptr) cout << " <-> ";
        curr = curr->next;
    }
    cout << " (дно)\n";
}

// Очистка памяти стека
void clearStrDStack(StrDStackNode*& top) {
    while (!isEmptyStrDS(top)) {
        char* val = popStrDS(top);
        delete[] val;
    }
}

// Удаление элемента с заданным ключом
void removeByKeyStrDS(StrDStackNode*& top, const char* targetKey) {
    StrDStackNode* temp = nullptr;

    while (!isEmptyStrDS(top)) {
        char* curr = popStrDS(top);
        if (strcmp(curr, targetKey) == 0) {
            delete[] curr;
            break;
        }
        pushStrDS(temp, curr);
        delete[] curr;
    }

    // Возвращаем снятые сверху элементы обратно в основной стек
    while (!isEmptyStrDS(temp)) {
        char* val = popStrDS(temp);
        pushStrDS(top, val);
        delete[] val;
    }
}

// Добавить K элементов перед элементом с заданным номером
void insertKBeforeIndexStrDS(StrDStackNode*& top, int index, int k, const char* items[]) {
    if (isEmptyStrDS(top) || index < 0 || k <= 0) return;

    StrDStackNode* temp = nullptr;
    int i = 0;

    // Снимаем элементы, стоящие перед заданным индексом
    while (!isEmptyStrDS(top) && i < index) {
        char* val = popStrDS(top);
        pushStrDS(temp, val);
        delete[] val;
        i++;
    }

    if (!isEmptyStrDS(top)) {
        for (int j = k - 1; j >= 0; --j) {
            pushStrDS(top, items[j]);
        }
    }

    // Возвращаем снятые элементы на вершину
    while (!isEmptyStrDS(temp)) {
        char* val = popStrDS(temp);
        pushStrDS(top, val);
        delete[] val;
    }
}

int main() {
    setlocale(LC_ALL, "ru");

    StackNode* sTop = nullptr;

    pushBottom(sTop, 20);
    pushBottom(sTop, 10);
    pushBottom(sTop, 30);
    printStack(sTop, "1. Исходный стек");

    pushTop(sTop, 5);
    pushBottom(sTop, 40);
    insertAtStack(sTop, 2, 99);
    printStack(sTop, "2. После вставки в начало(5), конец(40) и по индексу 2(99)");

    insertBeforeStack(sTop, 99, 77);
    insertAfterStack(sTop, 99, 88);
    printStack(sTop, "3. После вставки до(77) и после(88) числа 99");

    removeKAtStack(sTop, 2, 2);
    printStack(sTop, "4а. После удаления 2 элементов с индекса 2");

    insertKAtStack(sTop, 1, 2, 50);
    printStack(sTop, "4б. После добавления 2 элементов (50, 51) с индекса 1");

    insertionSortStack(sTop);
    printStack(sTop, "6. После сортировки методом вставки");

    duplicateStack(sTop);
    printStack(sTop, "Доп. После удвоения стека");

    clearStack(sTop);
    printStack(sTop, "7. После удаления стека");

    cout << "\n========== ДВУНАПРАВЛЕННЫЙ СТЕК (вариант 25) ==========\n";
    StrDStackNode* strTop = nullptr;

    pushBottomStrDS(strTop, "Alpha");
    pushBottomStrDS(strTop, "Beta");
    pushBottomStrDS(strTop, "Gamma");
    pushBottomStrDS(strTop, "Delta");
    printStrDStack(strTop, "1. Сформированный стек");

    removeByKeyStrDS(strTop, "Beta");
    printStrDStack(strTop, "2. После удаления элемента с ключом \"Beta\"");

    const char* newItems[] = { "One", "Two" };
    insertKBeforeIndexStrDS(strTop, 1, 2, newItems);
    printStrDStack(strTop, "3. После добавления 2 элементов перед индексом 1 (\"Gamma\")");

    clearStrDStack(strTop);
    printStrDStack(strTop, "4. После удаления стека");


    return 0;
}
