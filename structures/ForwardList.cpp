//реализация односвяз списка
#include "ForwardList.h"

// Конструктор: инициализирует пустой односвязный список
ForwardList::ForwardList() : head(nullptr) {
    name[0] = '\0';
}

// Деструктор: последовательно удаляет все узлы списка от головы до конца и освобождает память
ForwardList::~ForwardList() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// Устанавливает строковое имя списка (с защитой от переполнения буфера)
void ForwardList::setName(const char* n) {
    std::strncpy(name, n, 19);
    name[19] = '\0';
}

// Возвращает текущее имя списка
const char* ForwardList::getName() const {
    return name;
}

// Очищает текущий список и создаёт новый с одним начальным узлом keyBegin
void ForwardList::create(const std::string& keyBegin) {
    while (head != nullptr) deleteHead();
    head = new Node(keyBegin);
}

// Вставляет новый узел со значением key сразу после заданного узла targetNode за O(1)
void ForwardList::addNode(Node* targetNode, const std::string& key) {
    if (targetNode == nullptr) return;
    Node* newNode = new Node(key);
    newNode->next = targetNode->next;
    targetNode->next = newNode;
}

// Добавляет новый узел со значением key в конец списка (требует прохода до последнего элемента — O(n))
void ForwardList::addToEnd(const std::string& key) {
    Node* newNode = new Node(key);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

// Добавляет новый узел со значением key в начало (голову) списка за O(1)
void ForwardList::addToBeginning(const std::string& key) {
    Node* newNode = new Node(key);
    newNode->next = head;
    head = newNode;
}

// Вставляет новый узел перед узлом targetNode (ищет предшествующий узел проходом от головы — O(n))
void ForwardList::addBeforeNode(Node* targetNode, const std::string& key) {
    if (targetNode == nullptr || head == nullptr) return;
    if (head == targetNode) {
        addToBeginning(key);
        return;
    }
    Node* prev = head;
    while (prev->next != nullptr && prev->next != targetNode) {
        prev = prev->next;
    }
    if (prev->next == targetNode) {
        Node* newNode = new Node(key);
        newNode->next = targetNode;
        prev->next = newNode;
    }
}

// Удаляет узел, стоящий непосредственно после targetNode, за O(1)
void ForwardList::deleteAfterNode(Node* targetNode) {
    if (targetNode == nullptr || targetNode->next == nullptr) return;
    Node* toDelete = targetNode->next;
    targetNode->next = toDelete->next;
    delete toDelete;
}

// Удаляет первый узел (голову) списка за O(1)
void ForwardList::deleteHead() {
    if (head == nullptr) return;
    Node* temp = head;
    head = head->next;
    delete temp;
}

// Удаляет последний узел (хвост) списка (ищет предпоследний узел проходом от головы — O(n))
void ForwardList::deleteTail() {
    if (head == nullptr) return;
    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }
    Node* current = head;
    while (current->next->next != nullptr) {
        current = current->next;
    }
    delete current->next;
    current->next = nullptr;
}

// Удаляет узел, стоящий непосредственно перед targetNode, за O(n)
void ForwardList::deleteBeforeNode(Node* targetNode) {
    if (targetNode == nullptr || head == nullptr || head == targetNode) return;
    if (head->next == targetNode) {
        deleteHead();
        return;
    }
    Node* prev = head;
    while (prev->next != nullptr && prev->next->next != targetNode) {
        prev = prev->next;
    }
    if (prev->next != nullptr && prev->next->next == targetNode) {
        Node* toDelete = prev->next;
        prev->next = targetNode;
        delete toDelete;
    }
}

// Ищет первый узел со значением value и удаляет его из списка за O(n)
bool ForwardList::deleteByValue(const std::string& value) {
    if (head == nullptr) return false;
    if (head->key == value) {
        deleteHead();
        return true;
    }
    Node* current = head;
    while (current->next != nullptr && current->next->key != value) {
        current = current->next;
    }
    if (current->next != nullptr) {
        Node* toDelete = current->next;
        current->next = toDelete->next;
        delete toDelete;
        return true;
    }
    return false;
}

// Ищет узел со значением value последовательным проходом от головы (возвращает nullptr, если не найден)
Node* ForwardList::findNodeByValue(const std::string& value) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->key == value) return current;
        current = current->next;
    }
    return nullptr;
}

// Выводит имя односвязного списка и все его элементы в консоль в формате a -> b -> NULL
void ForwardList::print() const {
    std::cout << "Односвязный список " << name << ": ";
    Node* current = head;
    while (current != nullptr) {
        std::cout << current->key << " -> ";
        current = current->next;
    }
    std::cout << "NULL\n";
}

// Возвращает указатель на первый узел (голову) списка
Node* ForwardList::getFirst() const {
    return head;
}

// Сохраняет имя, количество элементов и все ключи списка в текстовый файловый поток
void ForwardList::save(std::ofstream& file) const {
    int count = 0;
    for (Node* c = head; c != nullptr; c = c->next) count++;
    file << name << " " << count << " ";
    for (Node* c = head; c != nullptr; c = c->next) file << c->key << " ";
    file << "\n";
}

// Очищает текущий список и загружает его элементы из текстового файлового потока
void ForwardList::load(std::ifstream& file) {
    while (head != nullptr) deleteHead();
    int count = 0;
    if (!(file >> name >> count)) return;
    for (int i = 0; i < count; ++i) {
        std::string val;
        if (file >> val) addToEnd(val);
    }
}
