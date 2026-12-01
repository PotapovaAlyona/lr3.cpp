//объявление узла 
#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <algorithm>

// Структура узла сбалансированного АВЛ-дерева
struct TNode {
    int key;
    int height;
    TNode* left;
    TNode* right;

    // Конструктор узла: записывает ключ, задаёт начальную высоту 1 и обнуляет указатели на потомков
    explicit TNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

// Класс «АВЛ-дерево» (самобалансирующееся двоичное дерево поиска)
class AVLTree {
private:
    TNode* root;
    char name[20];

    // Внутренние методы вычисления высоты и фактора баланса
    int getHeight(TNode* node) const;
    int getBalance(TNode* node) const;

    // Внутренние методы малых поворотов для восстановления баланса
    TNode* rightRotate(TNode* y);
    TNode* leftRotate(TNode* x);

    // Внутренние рекурсивные методы вставки, поиска минимума, удаления и поиска ключа
    TNode* insertNode(TNode* node, int key);
    TNode* minValueNode(TNode* node) const;
    TNode* removeNode(TNode* node, int key, bool& removed);
    TNode* searchNode(TNode* node, int key) const;

    // Внутренние рекурсивные методы очистки памяти, вывода, сохранения и подсчёта узлов
    void freeTree(TNode* node);
    void printHorizontal(TNode* node, int level) const;
    void saveNodes(TNode* node, std::ofstream& file) const;
    void countNodes(TNode* node, int& count) const;

public:
    // Конструктор и деструктор (освобождает память всех узлов дерева)
    AVLTree();
    ~AVLTree();

    // Управление именем дерева
    void setName(const char* n);
    const char* getName() const;

    // Основные операции над деревом: очистка, вставка, удаление, поиск, вывод и доступ к корню/размеру
    void create();
    void insert(int key);
    bool remove(int key);
    bool search(int key) const;
    void destroy();
    void print() const;
    TNode* getRoot() const;
    int getCount() const;

    // Текстовая сериализация и десериализация в файловый поток
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

#endif 
