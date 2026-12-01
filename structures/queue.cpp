//реализация очереди с указателем начало и конец
#include "queue.h"

// Конструктор: инициализирует пустую очередь и обнуляет её имя
Queue::Queue() : front(nullptr), rear(nullptr) {
    name[0] = '\0';
}

// Деструктор: последовательно удаляет все узлы очереди и освобождает память
Queue::~Queue() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
}

// Устанавливает строковое имя очереди (с защитой от переполнения буфера)
void Queue::setName(const char* n) {
    std::strncpy(name, n, 19);
    name[19] = '\0';
}

// Возвращает текущее имя очереди
const char* Queue::getName() const {
    return name;
}

// Очищает очередь от всех элементов и приводит её в начальное пустое состояние
void Queue::create() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
}

// Добавляет новый элемент data в конец (хвост) очереди за O(1)
void Queue::enqueue(const std::string& data) {
    Node* newNode = new Node(data);
    if (rear == nullptr) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

// Извлекает и возвращает первый элемент из начала (головы) очереди за O(1)
std::string Queue::dequeue() {
    if (front == nullptr) {
        throw std::runtime_error("Извлечение из пустой очереди");
    }
    Node* temp = front;
    std::string data = temp->key;
    front = front->next;
    if (front == nullptr) {
        rear = nullptr;
    }
    delete temp;
    return data;
}

// Возвращает значение первого элемента очереди без его удаления за O(1)
std::string Queue::peek() const {
    if (front == nullptr) {
        throw std::runtime_error("Очередь пуста");
    }
    return front->key;
}

// Выводит имя очереди и все её элементы от начала до конца в консоль
void Queue::print() const {
    std::cout << "Очередь " << name << ": ";
    Node* current = front;
    while (current != nullptr) {
        std::cout << current->key << " ";
        current = current->next;
    }
    std::cout << "\n";
}

// Сохраняет имя, количество элементов и все ключи очереди в текстовый файловый поток
void Queue::save(std::ofstream& file) const {
    int count = 0;
    for (Node* c = front; c != nullptr; c = c->next) count++;
    file << name << " " << count << " ";
    for (Node* c = front; c != nullptr; c = c->next) file << c->key << " ";
    file << "\n";
}

// Очищает очередь и загружает её элементы из текстового файлового потока
void Queue::load(std::ifstream& file) {
    create();
    int count = 0;
    if (!(file >> name >> count)) return;
    for (int i = 0; i < count; ++i) {
        std::string val;
        if (file >> val) enqueue(val);
    }
}
