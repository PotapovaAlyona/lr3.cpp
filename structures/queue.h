//класс очерель объявление
#ifndef QUEUE_H
#define QUEUE_H

#include "ForwardList.h"

// Класс «Очередь» 
class Queue {
private:
    Node* front;
    Node* rear;
    char name[20];

public:
    // Конструктор и деструктор
    Queue();
    ~Queue();

    // Управление именем очереди и её очистка
    void setName(const char* n);
    const char* getName() const;
    void create();

    // Основные операции очереди: добавление в конец, извлечение с начала, просмотр первого и вывод
    void enqueue(const std::string& data);
    std::string dequeue();
    std::string peek() const;
    void print() const;

    // Текстовая сериализация и десериализация в файловый поток
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

#endif
