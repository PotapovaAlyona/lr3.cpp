//реализация стека сохранение и восстановление
#include "stack.h"

// Конструктор: инициализирует пустой стек и обнуляет его имя
Stack::Stack() : top(nullptr) {
    name[0] = '\0';
}

// Деструктор: последовательно удаляет все узлы стека от вершины вниз и освобождает память
Stack::~Stack() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
}

// Устанавливает строковое имя стека
void Stack::setName(const char* n) {
    std::strncpy(name, n, 19);
    name[19] = '\0';
}

// Возвращает текущее имя стека
const char* Stack::getName() const {
    return name;
}

// Очищает стек от всех элементов и приводит его в пустое состояние
void Stack::create() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
}

// Помещает новый элемент data на вершину стека за O(1)
void Stack::push(const std::string& data) {
    Node* newNode = new Node(data);
    newNode->next = top;
    top = newNode;
}

// Снимает и возвращает верхний элемент с вершины стека за O(1)
std::string Stack::pop() {
    if (top == nullptr) {
        throw std::runtime_error("Извлечение из пустого стека");
    }
    Node* temp = top;
    std::string data = temp->key;
    top = top->next;
    delete temp;
    return data;
}

// Возвращает значение элемента на вершине стека без его удаления за O(1)
std::string Stack::peek() const {
    if (top == nullptr) {
        throw std::runtime_error("Стек пустой");
    }
    return top->key;
}

// Выводит имя стека и все его элементы сверху вниз в консоль
void Stack::print() const {
    std::cout << "Стек " << name << " (сверху вниз): ";
    Node* current = top;
    while (current != nullptr) {
        std::cout << current->key << " ";
        current = current->next;
    }
    std::cout << "\n";
}

// Сохраняет имя, количество элементов и все ключи стека в текстовый файловый поток
void Stack::save(std::ofstream& file) const {
    int count = 0;
    for (Node* c = top; c != nullptr; c = c->next) count++;
    file << name << " " << count << " ";
    for (Node* c = top; c != nullptr; c = c->next) file << c->key << " ";
    file << "\n";
}

// Очищает стек и загружает его элементы из файла (в обратном порядке, чтобы сохранить исходную вершину)
void Stack::load(std::ifstream& file) {
    create();
    int count = 0;
    if (!(file >> name >> count)) return;
    auto* temp = new std::string[count > 0 ? count : 1];
    for (int i = 0; i < count; ++i) {
        file >> temp[i];
    }
    for (int i = count - 1; i >= 0; --i) {
        push(temp[i]);
    }
    delete[] temp;
}
