//динамич массив
#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <stdexcept>

class DynamicArray {
private:
    std::string* data;
    int capacity;
    int size;
    char name[20];
//внутренни служеб метод
    void resizeIfNeeded();

public:
//выделеие памяти под нач емк
    explicit DynamicArray(int initialCapacity = 10);
    ~DynamicArray();
    //запрет копирования и присваивания
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    //управ именем структуры
    void setName(const char* n);
    const char* getName() const;
    //операции 
    void addToEnd(const std::string& value);
    void addAtIndex(int index, const std::string& value);
    void removeAtIndex(int index);
    std::string getElement(int index) const;
    void setElement(int index, const std::string& value);
    int getLength() const;
    void print() const;
//текстовая сериализация и десериализ
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

#endif // ARRAY_H
