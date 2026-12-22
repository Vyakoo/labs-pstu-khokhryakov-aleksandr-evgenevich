#include <iostream>
#include <string>


using namespace std;

// Узел очереди
struct QueueNode {
    int data;
    QueueNode* next;
};

struct Queue {
    QueueNode* front = nullptr;
    QueueNode* rear = nullptr;
};


bool isEmpty(const Queue& q) {
    return q.front == nullptr;
}

// Добавление в конец очереди
void enqueue(Queue& q, int val) {
    QueueNode* newNode = new QueueNode;
    newNode->data = val;
    newNode->next = nullptr;

    if (isEmpty(q)) {
        q.front = q.rear = newNode;
        return;
    }

    q.rear->next = newNode;
    q.rear = newNode;
}

// Извлечение из начала очереди 
int dequeue(Queue& q) {
    if (isEmpty(q)) return -1;

    QueueNode* temp = q.front;
    int val = temp->data;
    q.front = q.front->next;

    if (q.front == nullptr) {
        q.rear = nullptr;
    }

    delete temp;
    return val;
}

// Просмотр первого элемента
int frontVal(const Queue& q) {
    if (isEmpty(q)) return -1;
    return q.front->data;
}

// 7. Удаление очереди
void clearQueue(Queue& q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
}

// 5. Вывод очереди в консоль 
void printQueue(const Queue& q, const string& msg) {
    cout << msg << ": ";
    if (isEmpty(q)) {
        cout << "[Очередь пуста]\n";
        return;
    }

    QueueNode* curr = q.front;
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->next != nullptr) cout << " <- ";
        curr = curr->next;
    }
    cout << "\n";
}

// Добавление в начало очереди 
void pushFrontQ(Queue& q, int val) {
    Queue temp;
    enqueue(temp, val);
    while (!isEmpty(q)) {
        enqueue(temp, dequeue(q));
    }
    q = temp;
}

// Добавление в конец очереди
void pushBackQ(Queue& q, int val) {
    enqueue(q, val);
}

// Вставка по заданному индексу
void insertAtQ(Queue& q, int index, int val) {
    if (index <= 0 || isEmpty(q)) {
        pushFrontQ(q, val);
        return;
    }

    Queue temp;
    int i = 0;
    while (!isEmpty(q) && i < index) {
        enqueue(temp, dequeue(q));
        i++;
    }

    enqueue(temp, val);

    while (!isEmpty(q)) {
        enqueue(temp, dequeue(q));
    }

    q = temp;
}

// Вставка после заданного элемента
void insertAfterQ(Queue& q, int target, int val) {
    Queue temp;
    bool inserted = false;

    while (!isEmpty(q)) {
        int curr = dequeue(q);
        enqueue(temp, curr);
        if (curr == target && !inserted) {
            enqueue(temp, val);
            inserted = true;
        }
    }

    q = temp;
}

// Вставка перед заданным элементом
void insertBeforeQ(Queue& q, int target, int val) {
    Queue temp;
    bool inserted = false;

    while (!isEmpty(q)) {
        int curr = dequeue(q);
        if (curr == target && !inserted) {
            enqueue(temp, val);
            inserted = true;
        }
        enqueue(temp, curr);
    }

    q = temp;
}

// Удалить K элементов, начиная с заданного индекса
void removeKAtQ(Queue& q, int index, int k) {
    if (isEmpty(q) || k <= 0 || index < 0) return;

    Queue temp;
    int i = 0;

    // Перекладываем элементы до нужного индекса
    while (!isEmpty(q) && i < index) {
        enqueue(temp, dequeue(q));
        i++;
    }

    // Удаляем K элементов
    for (int j = 0; j < k && !isEmpty(q); ++j) {
        dequeue(q);
    }

    // Перекладываем оставшиеся элементы
    while (!isEmpty(q)) {
        enqueue(temp, dequeue(q));
    }

    q = temp;
}

// Добавить K элементов, начиная с заданного индекса
void insertKAtQ(Queue& q, int index, int k, int startVal) {
    for (int i = 0; i < k; ++i) {
        insertAtQ(q, index + i, startVal + i);
    }
}

// Сортировка методом вставки по возрастанию
void insertionSortQ(Queue& q) {
    cout << "-------------Сортировка по шагам--------------------" << endl;
    Queue sorted;

    while (!isEmpty(q)) {
        int curr = dequeue(q);
        Queue temp;
        bool inserted = false;

        // Переносим элементы из sorted в temp
        while (!isEmpty(sorted)) {
            int sVal = dequeue(sorted);
            if (!inserted && sVal > curr) {
                enqueue(temp, curr);
                inserted = true;
            }
            enqueue(temp, sVal);
        }

        if (!inserted) {
            enqueue(temp, curr);
        }

        sorted = temp;

        // Вывод очереди sorted на текущем шаге
        Queue printQ;
        while (!isEmpty(sorted)) {
            int val = dequeue(sorted);
            cout << val << " ";
            enqueue(printQ, val);
        }
        cout << "\n";
        sorted = printQ;
    }

    q = sorted;
}


// Удвоение элементов очереди
void duplicateQ(Queue& q) {
    Queue temp;
    while (!isEmpty(q)) {
        int val = dequeue(q);
        enqueue(temp, val);
        enqueue(temp, val);
    }
    q = temp;
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "================ ОЧЕРЕДЬ (FIFO) ================\n";
    Queue q;

    pushBackQ(q, 20);
    pushBackQ(q, 10);
    pushBackQ(q, 30);
    printQueue(q, "1. Исходная очередь");

    pushFrontQ(q, 5);
    pushBackQ(q, 40);
    insertAtQ(q, 2, 99);
    printQueue(q, "2. После вставки в начало(5), конец(40) и по индексу 2(99)");

    insertBeforeQ(q, 99, 77);
    insertAfterQ(q, 99, 88);
    printQueue(q, "3. После вставки до(77) и после(88) числа 99");

    removeKAtQ(q, 2, 2);
    printQueue(q, "4а. После удаления 2 элементов с индекса 2");

    insertKAtQ(q, 1, 2, 50);
    printQueue(q, "4б. После добавления 2 элементов (50, 51) с индекса 1");

    insertionSortQ(q);
    printQueue(q, "6. После сортировки методом вставки");

    duplicateQ(q);
    printQueue(q, "Доп. После удвоения очереди");

    clearQueue(q);
    printQueue(q, "7. После удаления очереди");

    return 0;
}
