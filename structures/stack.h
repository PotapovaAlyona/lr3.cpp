//объявление класса стек
#ifndef STACK_H
#define STACK_H

#include "ForwardList.h"

// Класс «Стек»
class Stack {
private:
    Node* top;
    char name[20];

public:
    // Конструктор и деструктор 
    Stack();
    ~Stack();

    // Управление именем стека и его очистка
    void setName(const char* n);
    const char* getName() const;
    void create();

    // Основные операции стека: добавление на вершину, извлечение с вершины, просмотр верхнего и вывод
    void push(const std::string& data);
    std::string pop();
    std::string peek() const;
    void print() const;

    // Текстовая сериализация и десериализация в файловый поток
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

#endif
