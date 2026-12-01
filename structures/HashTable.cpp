//реализация хэш таблицы
#include "HashTable.h"
// 1. ChainHashTable  методом цепочек


// Конструктор выделяет массив из 10 бакетов (указателей на цепочки)
ChainHashTable::ChainHashTable() : tableSize(10), elementCount(0) {
    table = new ChainNode*[tableSize];
    for (int i = 0; i < tableSize; ++i) table[i] = nullptr;
    tableName[0] = '\0';
}

// Конструктор с заданным размером таблицы
ChainHashTable::ChainHashTable(int size) : elementCount(0) {
    if (size <= 0) size = 10;
    tableSize = size;
    table = new ChainNode*[tableSize];
    for (int i = 0; i < tableSize; ++i) table[i] = nullptr;
    tableName[0] = '\0';
}

// Деструктор: удаляет все узлы во всех цепочках и освобождает массив бакетов
ChainHashTable::~ChainHashTable() {
    for (int i = 0; i < tableSize; ++i) {
        ChainNode* curr = table[i];
        while (curr != nullptr) {
            ChainNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }
    delete[] table;
}

// Хеш-функция  преобразует строку в индекс бакета
int ChainHashTable::hashFunction(const char* key) const {
    unsigned long hash = 5381;
    int c;
    while ((c = static_cast<unsigned char>(*key++))) {
        hash = ((hash << 5) + hash) + c;
    }
    return static_cast<int>(hash % tableSize);
}

// Устанавливает строковое имя таблицы 
void ChainHashTable::setName(const char* name) {
    std::strncpy(tableName, name, 19);
    tableName[19] = '\0';
}

// Возвращает текущее имя таблицы
const char* ChainHashTable::getName() const {
    return tableName;
}

// Добавляет уникальный ключ в начало односвязного списка 
void ChainHashTable::insert(const char* key) {
    if (contains(key)) return;
    int idx = hashFunction(key);
    auto* newNode = new ChainNode(key);
    newNode->next = table[idx];
    table[idx] = newNode;
    elementCount++;
}

// Проверяет наличие ключа в цепочке по вычисленному индексу бакета 
bool ChainHashTable::contains(const char* key) const {
    int idx = hashFunction(key);
    ChainNode* curr = table[idx];
    while (curr != nullptr) {
        if (std::strcmp(curr->key, key) == 0) return true;
        curr = curr->next;
    }
    return false;
}

// Удаляет узел с заданным ключом из цепочки бакета 
bool ChainHashTable::remove(const char* key) {
    int idx = hashFunction(key);
    ChainNode* curr = table[idx];
    ChainNode* prev = nullptr;
    while (curr != nullptr) {
        if (std::strcmp(curr->key, key) == 0) {
            if (prev == nullptr) table[idx] = curr->next;
            else prev->next = curr->next;
            delete curr;
            elementCount--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// Выводит все непустые бакеты и их цепочки элементов в консоль
void ChainHashTable::print() const {
    std::cout << "Хеш-таблица (цепочки) " << tableName << ":\n";
    for (int i = 0; i < tableSize; ++i) {
        if (table[i] != nullptr) {
            std::cout << "  [" << i << "]: ";
            for (ChainNode* c = table[i]; c != nullptr; c = c->next) {
                std::cout << c->key << " -> ";
            }
            std::cout << "NULL\n";
        }
    }
}

// Сохраняет имя, количество элементов и все ключи таблицы в текстовый файловый поток
void ChainHashTable::save(std::ofstream& file) const {
    file << tableName << " " << elementCount << " ";
    for (int i = 0; i < tableSize; ++i) {
        for (ChainNode* c = table[i]; c != nullptr; c = c->next) {
            file << c->key << " ";
        }
    }
    file << "\n";
}

// Загружает имя, количество элементов и ключи таблицы из текстового файлового потока
void ChainHashTable::load(std::ifstream& file) {
    int count = 0;
    if (!(file >> tableName >> count)) return;
    for (int i = 0; i < count; ++i) {
        std::string val;
        if (file >> val) insert(val.c_str());
    }
}
// 2. OpenHashTable (двойное хеширование)

// Конструктор выделяет таблицу на 11 ячеек и массив флагов удаления 
OpenHashTable::OpenHashTable() : tableSize(11), elementCount(0) {
    table = new char*[tableSize];
    isDeleted = new bool[tableSize];
    for (int i = 0; i < tableSize; ++i) {
        table[i] = nullptr;
        isDeleted[i] = false;
    }
    tableName[0] = '\0';
}

// Конструктор с заданным размером таблицы
OpenHashTable::OpenHashTable(int size) : elementCount(0) {
    if (size <= 0) size = 11;
    tableSize = size;
    table = new char*[tableSize];
    isDeleted = new bool[tableSize];
    for (int i = 0; i < tableSize; ++i) {
        table[i] = nullptr;
        isDeleted[i] = false;
    }
    tableName[0] = '\0';
}

// Деструктор: освобождает память под каждую строку и служебные массивы
OpenHashTable::~OpenHashTable() {
    for (int i = 0; i < tableSize; ++i) {
        delete[] table[i];
    }
    delete[] table;
    delete[] isDeleted;
}

// Первичная хеш-функция (djb2): вычисляет начальный индекс ячейки
int OpenHashTable::hashFunction1(const char* key) const {
    unsigned long hash = 5381;
    int c;
    while ((c = static_cast<unsigned char>(*key++))) {
        hash = ((hash << 5) + hash) + c;
    }
    return static_cast<int>(hash % tableSize);
}

// Вторичная хеш-функция: вычисляет ненулевой шаг смещения при коллизии (пробировании)
int OpenHashTable::hashFunction2(const char* key) const {
    unsigned long hash = 0;
    int c;
    while ((c = static_cast<unsigned char>(*key++))) {
        hash = hash * 31 + c;
    }
    int step = 7 - static_cast<int>(hash % 7);
    if (step % tableSize == 0) step = 1;
    return step;
}

// Устанавливает строковое имя таблицы
void OpenHashTable::setName(const char* name) {
    std::strncpy(tableName, name, 19);
    tableName[19] = '\0';
}

// Возвращает текущее имя таблицы
const char* OpenHashTable::getName() const {
    return tableName;
}

// Вставляет ключ в таблицу с разрешением коллизий методом двойного хеширования:
void OpenHashTable::insert(const char* key) {
    if (elementCount >= tableSize || contains(key)) return;
    int idx = hashFunction1(key);
    int step = hashFunction2(key);
    int firstDeleted = -1;

    for (int i = 0; i < tableSize; ++i) {
        int probe = (idx + i * step) % tableSize;
        if (table[probe] == nullptr) {
            if (isDeleted[probe]) {
                if (firstDeleted == -1) firstDeleted = probe;
            } else {
                int target = (firstDeleted != -1) ? firstDeleted : probe;
                table[target] = new char[std::strlen(key) + 1];
                std::strcpy(table[target], key);
                isDeleted[target] = false;
                elementCount++;
                return;
            }
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted] = new char[std::strlen(key) + 1];
        std::strcpy(table[firstDeleted], key);
        isDeleted[firstDeleted] = false;
        elementCount++;
    }
}

// Ищет ключ по последовательности пробирования (останавливается только на полностью пустой ячейке)
bool OpenHashTable::contains(const char* key) const {
    int idx = hashFunction1(key);
    int step = hashFunction2(key);

    for (int i = 0; i < tableSize; ++i) {
        int probe = (idx + i * step) % tableSize;
        if (table[probe] == nullptr && !isDeleted[probe]) {
            return false;
        }
        if (table[probe] != nullptr && std::strcmp(table[probe], key) == 0) {
            return true;
        }
    }
    return false;
}

// Удаляет ключ из ячейки и помечает её флагом isDeleted = true, чтобы не разорвать цепочку поиска
bool OpenHashTable::remove(const char* key) {
    int idx = hashFunction1(key);
    int step = hashFunction2(key);

    for (int i = 0; i < tableSize; ++i) {
        int probe = (idx + i * step) % tableSize;
        if (table[probe] == nullptr && !isDeleted[probe]) {
            return false;
        }
        if (table[probe] != nullptr && std::strcmp(table[probe], key) == 0) {
            delete[] table[probe];
            table[probe] = nullptr;
            isDeleted[probe] = true;
            elementCount--;
            return true;
        }
    }
    return false;
}

// Выводит все занятые ячейки и хранящиеся в них ключи в консоль
void OpenHashTable::print() const {
    std::cout << "Хеш-таблица (двойное хеширование) " << tableName << ":\n";
    for (int i = 0; i < tableSize; ++i) {
        if (table[i] != nullptr) {
            std::cout << "  [" << i << "]: " << table[i] << "\n";
        }
    }
}

// Сохраняет имя, количество элементов и все ключи таблицы в текстовый файловый поток
void OpenHashTable::save(std::ofstream& file) const {
    file << tableName << " " << elementCount << " ";
    for (int i = 0; i < tableSize; ++i) {
        if (table[i] != nullptr) file << table[i] << " ";
    }
    file << "\n";
}

// Загружает имя, количество элементов и ключи таблицы из текстового файлового потока
void OpenHashTable::load(std::ifstream& file) {
    int count = 0;
    if (!(file >> tableName >> count)) return;
    for (int i = 0; i < count; ++i) {
        std::string val;
        if (file >> val) insert(val.c_str());
    }
}
