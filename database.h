#ifndef DATABASE_H
#define DATABASE_H

#include <sstream>
#include "structures/array.h"
#include "structures/ForwardList.h"
#include "structures/DoubleList.h"
#include "structures/stack.h"
#include "structures/queue.h"
#include "structures/tree.h"
#include "structures/HashTable.h"

// Максимальное количество экземпляров каждого типа структур в базе данных
constexpr int MAX_STRUCTURES = 10;

// Класс-менеджер базы данных для хранения, поиска и обработки всех структур данных
class Database {
private:
    DynamicArray arrays[MAX_STRUCTURES];
    ForwardList forwardLists[MAX_STRUCTURES];
    DoubleList doubleLists[MAX_STRUCTURES];
    Stack stacks[MAX_STRUCTURES];
    Queue queues[MAX_STRUCTURES];
    AVLTree trees[MAX_STRUCTURES];
    ChainHashTable chainTables[MAX_STRUCTURES];
    OpenHashTable openTables[MAX_STRUCTURES];

    int arrayCount;
    int forwardListCount;
    int doubleListCount;
    int stackCount;
    int queueCount;
    int treeCount;
    int chainTableCount;
    int openTableCount;

    // Внутренние методы поиска конкретной структуры по её строковому имени
    DynamicArray* findArray(const char* name);
    ForwardList* findForwardList(const char* name);
    DoubleList* findDoubleList(const char* name);
    Stack* findStack(const char* name);
    Queue* findQueue(const char* name);
    AVLTree* findTree(const char* name);
    ChainHashTable* findChainTable(const char* name);
    OpenHashTable* findOpenTable(const char* name);

public:
    // Конструктор и деструктор базы данных
    Database();
    ~Database();

    // Инициализация пустой базы и очистка всех структур
    void init();
    void destroy();

    // Разбор и выполнение текстовойоманды 
    void processCommand(const std::string& command);

    // Сохранение и загрузка всех структур базы данных в текстовый файл
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif
