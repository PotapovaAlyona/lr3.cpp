//объявление узла 
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <fstream>
#include <cstring>

// Узел односвязного списка =
struct ChainNode {
    char* key;
    ChainNode* next;

    // Конструктор: выделяет память под копию ключа и обнуляет указатель next
    explicit ChainNode(const char* k) {
        key = new char[std::strlen(k) + 1];
        std::strcpy(key, k);
        next = nullptr;
    }

    // Деструктор: освобождает динамическую память ключа
    ~ChainNode() {
        delete[] key;
    }

    // Запрет копирования и присваивания
    ChainNode(const ChainNode&) = delete;
    ChainNode& operator=(const ChainNode&) = delete;
};

// Класс «Хеш-таблица с методом цепочек»
class ChainHashTable {
private:
    ChainNode** table;
    int tableSize;
    int elementCount;
    char tableName[20];

    // Хеш-функция: вычисляет индекс бакета по строковому ключу
    int hashFunction(const char* key) const;

public:
    // Конструкторы и деструктор
    ChainHashTable();
    explicit ChainHashTable(int size);
    ~ChainHashTable();

    // Запрет копирования и присваивания
    ChainHashTable(const ChainHashTable&) = delete;
    ChainHashTable& operator=(const ChainHashTable&) = delete;

    // Управление именем таблицы
    void setName(const char* name);
    const char* getName() const;

    // Основные операции над множеством ключей (вставка, поиск, удаление, вывод)
    void insert(const char* key);
    bool contains(const char* key) const;
    bool remove(const char* key);
    void print() const;

    // Текстовая сериализация и десериализация в файловый поток
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

// Класс «Хеш-таблица с открытой адресацией» (двойное хеширование)
class OpenHashTable {
private:
    char** table;
    bool* isDeleted;
    int tableSize;
    int elementCount;
    char tableName[20];

    // Первичная и вторичная хеш-функции для вычисления индекса и шага смещения
    int hashFunction1(const char* key) const;
    int hashFunction2(const char* key) const;

public:
    // Конструкторы и деструктор
    OpenHashTable();
    explicit OpenHashTable(int size);
    ~OpenHashTable();

    // Запрет копирования и присваивания
    OpenHashTable(const OpenHashTable&) = delete;
    OpenHashTable& operator=(const OpenHashTable&) = delete;

    // Управление именем таблицы
    void setName(const char* name);
    const char* getName() const;

    // Основные операции над ключами (вставка, поиск, удаление, вывод)
    void insert(const char* key);
    bool contains(const char* key) const;
    bool remove(const char* key);
    void print() const;

    // Текстовая сериализация и десериализация в файловый поток
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

#endif 
