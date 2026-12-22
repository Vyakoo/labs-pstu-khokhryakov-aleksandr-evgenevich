#include <iostream>
#include <cstring>

using namespace std;

// Однонаправленый список
struct SNode {
    int data;     
    SNode* next;  
};

SNode* createSNode(int val) {
    SNode* node = new SNode; 
    node->data = val;        
    node->next = nullptr;    
    return node;            
}

// Вывод списка
void printSList(SNode* head, const string& msg) {
    cout << msg << ": ";
    if (head == nullptr) {
        cout << "[Список пуст]\n";
        return;
    }

   
    SNode* curr = head; 
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->next != nullptr) cout << " -> ";
        curr = curr->next;                         // Шагаем к следующему узлу
    }
    cout << "\n";
}


void clearSList(SNode*& head) {
    while (head != nullptr) {
        SNode* temp = head; // Запоминаем текущий узел
        head = head->next;  
        delete temp;
    }
}

// Добавление элемента в самое начало списка
void pushFrontS(SNode*& head, int val) {
    SNode* newNode = createSNode(val);
    newNode->next = head;
    head = newNode;       // Превым узлом стал новый
}

// Добавление элемента в конец списка
void pushBackS(SNode*& head, int val) {
    SNode* newNode = createSNode(val);

    // Если список пустой
    if (head == nullptr) {
        head = newNode;
        return;
    }

    // Идем в конец списка
    SNode* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = newNode; // Прицепляем новый узел к хвосту
}

// Вставка по индексу
void insertAtS(SNode*& head, int index, int val) {
    if (index <= 0 || head == nullptr) {
        pushFrontS(head, val);
        return;
    }

    // Останавливаемся на позиции index - 1
    SNode* curr = head;
    for (int i = 0; i < index - 1 && curr->next != nullptr; ++i) {
        curr = curr->next;
    }

    // Вклиниваем новый узел между текущим и следующим
    SNode* newNode = createSNode(val);
    newNode->next = curr->next;
    curr->next = newNode;
}

// Вставка после заданного значения
void insertAfterS(SNode* head, int target, int val) {
    SNode* curr = head; // Можно и просто head использовать но чтобы не путаться так.
    while (curr != nullptr && curr->data != target) {
        curr = curr->next;
    }

    if (curr != nullptr) {
        SNode* newNode = createSNode(val);
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

// Вставка перед заданным значением
void insertBeforeS(SNode*& head, int target, int val) {
    if (head == nullptr) return;

    if (head->data == target) {
        pushFrontS(head, val);
        return;
    }

    SNode* curr = head;
    while (curr->next != nullptr && curr->next->data != target) {
        curr = curr->next;
    }

    if (curr->next != nullptr) {
        SNode* newNode = createSNode(val);
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

// Удалить K элементов, начиная с заданного индекса
void removeKAtS(SNode*& head, int index, int k) {
    if (head == nullptr || k <= 0 || index < 0) return;

    if (index == 0) {
        for (int i = 0; i < k && head != nullptr; ++i) {
            SNode* toDelete = head;
            head = head->next;
            delete toDelete;
        }
        return;
    }

    SNode* prev = head; // Предыдущий
    for (int i = 0; i < index - 1 && prev != nullptr; ++i) {
        prev = prev->next;
    }

    if (prev == nullptr || prev->next == nullptr) return; // Проверка есть ли что удалять

    for (int i = 0; i < k && prev->next != nullptr; ++i) {
        SNode* toDelete = prev->next;
        prev->next = toDelete->next;
        delete toDelete;
    }
}

// Добавить K элементов, начиная с заданного индекса
void insertKAtS(SNode*& head, int index, int k, int startVal) {
    for (int i = 0; i < k; ++i) {
        insertAtS(head, index + i, startVal + i);
    }
}

// Сортировка вставками по возрастанию
void insertionSortS(SNode*& head) {
    cout << "----------Сортировка по этапам----------" << endl;
    SNode* sorted = nullptr;
    SNode* curr = head;

    while (curr != nullptr) {
        SNode* nextNode = curr->next;

        if (sorted == nullptr || sorted->data >= curr->data) {
            curr->next = sorted;
            sorted = curr;
        } else {
            SNode* temp = sorted;
            while (temp->next != nullptr && temp->next->data < curr->data) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }

        // Вывод отсортированной части на текущем шаге
        for (SNode* t = sorted; t != nullptr; t = t->next) cout << t->data << " ";
        cout << "\n";

        curr = nextNode;
    }
    head = sorted;
}


// Удвоение списка (дублирование эл.)
void duplicateS(SNode* head) {
    SNode* curr = head;
    while (curr != nullptr) {
        SNode* copyNode = createSNode(curr->data);
        copyNode->next = curr->next;
        curr->next = copyNode;
        curr = copyNode->next; // Перешагиваем через близнеца к следующему оригиналу
    }
}

// Двунаправленный список -------------------------------------------------------------------------------------

struct DNode {
    int data;     
    DNode* prev;  
    DNode* next;  
};

DNode* createDNode(int val) {
    DNode* node = new DNode;
    node->data = val;
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

// Вывод двунаправленного списка
void printDList(DNode* head, const string& msg) {
    cout << msg << ": ";
    if (head == nullptr) {
        cout << "[Список пуст]\n";
        return;
    }

    DNode* curr = head;
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->next != nullptr) cout << " <-> ";
        curr = curr->next;
    }
    cout << "\n";
}

// Очистка памяти двунаправленного списка
void clearDList(DNode*& head, DNode*& tail) {
    while (head != nullptr) {
        DNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

// Добавление в начало
void pushFrontD(DNode*& head, DNode*& tail, int val) {
    DNode* newNode = createDNode(val);
    if (head == nullptr) {
        head = tail = newNode;
        return;
    }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
}

// Добавление в конец
void pushBackD(DNode*& head, DNode*& tail, int val) {
    DNode* newNode = createDNode(val);
    if (tail == nullptr) {
        head = tail = newNode;
        return;
    }
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
}

// Вставка по индексу
void insertAtD(DNode*& head, DNode*& tail, int index, int val) {
    if (index <= 0 || head == nullptr) {
        pushFrontD(head, tail, val);
        return;
    }

    DNode* curr = head;
    for (int i = 0; i < index && curr != nullptr; ++i) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        pushBackD(head, tail, val);
        return;
    }

    DNode* newNode = createDNode(val);
    newNode->prev = curr->prev;
    newNode->next = curr;
    curr->prev->next = newNode;
    curr->prev = newNode;
}

// Вставка после заданного элемента
void insertAfterD(DNode* head, DNode*& tail, int target, int val) {
    DNode* curr = head;
    while (curr != nullptr && curr->data != target) {
        curr = curr->next;
    }

    if (curr == nullptr) return;

    if (curr == tail) {
        pushBackD(head, tail, val);
        return;
    }

    DNode* newNode = createDNode(val);
    newNode->next = curr->next;
    newNode->prev = curr;
    curr->next->prev = newNode;
    curr->next = newNode;
}

// Вставка перед заданным элементом
void insertBeforeD(DNode*& head, DNode*& tail, int target, int val) {
    DNode* curr = head;
    while (curr != nullptr && curr->data != target) {
        curr = curr->next;
    }
    if (curr == nullptr) return;

    if (curr == head) {
        pushFrontD(head, tail, val);
        return;
    }

    DNode* newNode = createDNode(val);
    newNode->prev = curr->prev;
    newNode->next = curr;
    curr->prev->next = newNode;
    curr->prev = newNode;
}

// Удалить K элементов начиная с заданного индекса
void removeKAtD(DNode*& head, DNode*& tail, int index, int k) {
    if (head == nullptr || k <= 0 || index < 0) return;

    DNode* curr = head;
    for (int i = 0; i < index && curr != nullptr; ++i) {
        curr = curr->next;
    }

    for (int i = 0; i < k && curr != nullptr; ++i) {
        DNode* toDelete = curr;
        curr = curr->next;

        if (toDelete->prev != nullptr) toDelete->prev->next = toDelete->next;
        else head = toDelete->next;

        if (toDelete->next != nullptr) toDelete->next->prev = toDelete->prev;
        else tail = toDelete->prev;

        delete toDelete;
    }
}

// Добавить K элементов начиная с заданного индекса
void insertKAtD(DNode*& head, DNode*& tail, int index, int k, int startVal) {
    for (int i = 0; i < k; ++i) {
        insertAtD(head, tail, index + i, startVal + i);
    }
}


void insertionSortD(DNode* head) {
    cout << "----------Сортировка по этапам----------" << endl;
    if (head == nullptr || head->next == nullptr) return;

    DNode* curr = head->next;
    while (curr != nullptr) {
        int key = curr->data;
        DNode* scan = curr->prev;

        while (scan != nullptr && scan->data > key) {
            scan->next->data = scan->data;
            scan = scan->prev;
        }

        if (scan == nullptr) head->data = key;
        else scan->next->data = key;

        // Вывод текущего состояния списка
        for (DNode* t = head; t != nullptr; t = t->next) cout << t->data << " ";
        cout << "\n";

        curr = curr->next;
    }
}


// Удвоение списка (дублирование эл.)
void duplicateD(DNode* head, DNode*& tail) {
    DNode* curr = head;
    while (curr != nullptr) {
        DNode* copyNode = createDNode(curr->data);
        copyNode->next = curr->next;
        copyNode->prev = curr;

        if (curr->next != nullptr) curr->next->prev = copyNode;
        else tail = copyNode;

        curr->next = copyNode;
        curr = copyNode->next;
    }
}

struct StrDNode {
    char* key;
    StrDNode* prev;
    StrDNode* next;
};

StrDNode* createStrDNode(const char* str) {
    StrDNode* node = new StrDNode;
    node->key = new char[strlen(str) + 1];
    strcpy(node->key, str);
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

void printStrDList(StrDNode* head, const string& msg) {
    cout << msg << ": ";
    if (head == nullptr) {
        cout << "[Список пуст]\n";
        return;
    }

    StrDNode* curr = head;
    while (curr != nullptr) {
        cout << "\"" << curr->key << "\"";
        if (curr->next != nullptr) cout << " <-> ";
        curr = curr->next;
    }
    cout << "\n";
}

void clearStrDList(StrDNode*& head, StrDNode*& tail) {
    while (head != nullptr) {
        StrDNode* temp = head;
        head = head->next;
        delete[] temp->key;
        delete temp;
    }
    tail = nullptr;
}

// Формирование списка
void pushBackStrD(StrDNode*& head, StrDNode*& tail, const char* str) {
    StrDNode* newNode = createStrDNode(str);
    if (tail == nullptr) {
        head = tail = newNode;
        return;
    }
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
}

// Удаление элемента с заданным ключом
void removeByKeyStrD(StrDNode*& head, StrDNode*& tail, const char* targetKey) {
    StrDNode* curr = head;
    while (curr != nullptr) {
        if (strcmp(curr->key, targetKey) == 0) {
            if (curr->prev != nullptr) curr->prev->next = curr->next;
            else head = curr->next;

            if (curr->next != nullptr) curr->next->prev = curr->prev;
            else tail = curr->prev;

            delete[] curr->key;
            delete curr;
            return;
        }
        curr = curr->next;
    }
}

// Добавить K элементов перед элементом с заданным номером
void insertKBeforeIndexStrD(StrDNode*& head, StrDNode*& tail, int index, int k, const char* items[]) {
    if (head == nullptr || index < 0 || k <= 0) return;

    StrDNode* target = head;
    for (int i = 0; i < index && target != nullptr; ++i) {
        target = target->next;
    }

    if (target == nullptr) return;

    for (int i = 0; i < k; ++i) {
        StrDNode* newNode = createStrDNode(items[i]);
        newNode->next = target;
        newNode->prev = target->prev;

        if (target->prev != nullptr) target->prev->next = newNode;
        else head = newNode;

        target->prev = newNode;
    }
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "================ 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК ================\n";
    SNode* sHead = nullptr;

    pushBackS(sHead, 20);
    pushBackS(sHead, 10);
    pushBackS(sHead, 30);
    printSList(sHead, "1. Исходный список");

    pushFrontS(sHead, 5);
    pushBackS(sHead, 40);
    insertAtS(sHead, 2, 99);
    printSList(sHead, "2. После вставки в начало(5), конец(40) и по индексу 2(99)");

    insertBeforeS(sHead, 99, 77);
    insertAfterS(sHead, 99, 88);
    printSList(sHead, "3. После вставки до(77) и после(88) числа 99");

    removeKAtS(sHead, 2, 2);
    printSList(sHead, "4а. После удаления 2 элементов с индекса 2");

    insertKAtS(sHead, 1, 2, 50);
    printSList(sHead, "4б. После добавления 2 элементов (50, 51) с индекса 1");

    insertionSortS(sHead);
    printSList(sHead, "6. После сортировки методом вставки");

    duplicateS(sHead);
    printSList(sHead, "7. После удвоения списка");

    clearSList(sHead);

    cout << "\n================ 2. ДВУНАПРАВЛЕННЫЙ СПИСОК ================\n";
    DNode* dHead = nullptr;
    DNode* dTail = nullptr;

    pushBackD(dHead, dTail, 20);
    pushBackD(dHead, dTail, 10);
    pushBackD(dHead, dTail, 30);
    printDList(dHead, "1. Исходный список");

    pushFrontD(dHead, dTail, 5);
    pushBackD(dHead, dTail, 40);
    insertAtD(dHead, dTail, 2, 99);
    printDList(dHead, "2. После вставки в начало(5), конец(40) и по индексу 2(99)");

    insertBeforeD(dHead, dTail, 99, 77);
    insertAfterD(dHead, dTail, 99, 88);
    printDList(dHead, "3. После вставки до(77) и после(88) числа 99");

    removeKAtD(dHead, dTail, 2, 2);
    printDList(dHead, "4а. После удаления 2 элементов с индекса 2");

    insertKAtD(dHead, dTail, 1, 2, 50);
    printDList(dHead, "4б. После добавления 2 элементов (50, 51) с индекса 1");

    insertionSortD(dHead);
    printDList(dHead, "6. После сортировки методом вставки");

    duplicateD(dHead, dTail);
    printDList(dHead, "7. После удвоения списка");

    clearDList(dHead, dTail);

    cout << "\n========== 3. ДВУНАПРАВЛЕННЫЙ СПИСОК (вариант 25) ==========\n";
    StrDNode* strHead = nullptr;
    StrDNode* strTail = nullptr;

    pushBackStrD(strHead, strTail, "Alpha");
    pushBackStrD(strHead, strTail, "Beta");
    pushBackStrD(strHead, strTail, "Gamma");
    pushBackStrD(strHead, strTail, "Delta");
    printStrDList(strHead, "1. Сформированный список");

    removeByKeyStrD(strHead, strTail, "Beta");
    printStrDList(strHead, "2. После удаления элемента с ключом \"Beta\"");

    const char* newItems[] = { "One", "Two" };
    insertKBeforeIndexStrD(strHead, strTail, 1, 2, newItems);
    printStrDList(strHead, "3. После добавления 2 элементов перед индексом 1 (\"Gamma\")");

    clearStrDList(strHead, strTail);

    return 0;
}
