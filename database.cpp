#include "database.h"

Database::Database() {
    init();
}

Database::~Database() {
    destroy();
}

void Database::init() {
    arrayCount = forwardListCount = doubleListCount = 0;
    stackCount = queueCount = treeCount = 0;
    chainTableCount = openTableCount = 0;
}

void Database::destroy() {
    for (int i = 0; i < treeCount; ++i) trees[i].destroy();
    init();
}

DynamicArray* Database::findArray(const char* name) {
    for (int i = 0; i < arrayCount; ++i)
        if (std::strcmp(arrays[i].getName(), name) == 0) return &arrays[i];
    return nullptr;
}

ForwardList* Database::findForwardList(const char* name) {
    for (int i = 0; i < forwardListCount; ++i)
        if (std::strcmp(forwardLists[i].getName(), name) == 0) return &forwardLists[i];
    return nullptr;
}

DoubleList* Database::findDoubleList(const char* name) {
    for (int i = 0; i < doubleListCount; ++i)
        if (std::strcmp(doubleLists[i].getName(), name) == 0) return &doubleLists[i];
    return nullptr;
}

Stack* Database::findStack(const char* name) {
    for (int i = 0; i < stackCount; ++i)
        if (std::strcmp(stacks[i].getName(), name) == 0) return &stacks[i];
    return nullptr;
}

Queue* Database::findQueue(const char* name) {
    for (int i = 0; i < queueCount; ++i)
        if (std::strcmp(queues[i].getName(), name) == 0) return &queues[i];
    return nullptr;
}

AVLTree* Database::findTree(const char* name) {
    for (int i = 0; i < treeCount; ++i)
        if (std::strcmp(trees[i].getName(), name) == 0) return &trees[i];
    return nullptr;
}

ChainHashTable* Database::findChainTable(const char* name) {
    for (int i = 0; i < chainTableCount; ++i)
        if (std::strcmp(chainTables[i].getName(), name) == 0) return &chainTables[i];
    return nullptr;
}

OpenHashTable* Database::findOpenTable(const char* name) {
    for (int i = 0; i < openTableCount; ++i)
        if (std::strcmp(openTables[i].getName(), name) == 0) return &openTables[i];
    return nullptr;
}

void Database::processCommand(const std::string& command) {
    std::istringstream iss(command);
    std::string cmd, name, arg1, arg2;
    int idx = 0;
    iss >> cmd;

    // --- 1. Динамический массив (M) ---
    if (cmd == "MPUSHTOEND") {
        iss >> name >> arg1;
        DynamicArray* arr = findArray(name.c_str());
        if (!arr && arrayCount < MAX_STRUCTURES) {
            arr = &arrays[arrayCount++];
            arr->setName(name.c_str());
            std::cout << "Создан новый массив: " << name << "\n";
        }
        if (arr) { arr->addToEnd(arg1); std::cout << arg1 << "\n"; }
    } else if (cmd == "MPUSHTOINDEX") {
        iss >> name >> idx >> arg1;
        if (auto* arr = findArray(name.c_str())) { arr->addAtIndex(idx, arg1); std::cout << arg1 << "\n"; }
    } else if (cmd == "MGET") {
        iss >> name >> idx;
        if (auto* arr = findArray(name.c_str())) std::cout << arr->getElement(idx) << "\n";
    } else if (cmd == "MDEL") {
        iss >> name >> idx;
        if (auto* arr = findArray(name.c_str())) {
            arr->removeAtIndex(idx);
            std::cout << "Удален элемент по индексу " << idx << " из массива " << name << "\n";
        }
    } else if (cmd == "MSET") {
        iss >> name >> idx >> arg1;
        if (auto* arr = findArray(name.c_str())) {
            arr->setElement(idx, arg1);
            std::cout << "Заменен элемент по индексу " << idx << " на " << arg1 << "\n";
        }
    } else if (cmd == "MLENGTH") {
        iss >> name;
        if (auto* arr = findArray(name.c_str())) std::cout << arr->getLength() << "\n";
    }

    // --- 2. Односвязный список (F) ---
    else if (cmd == "FPUSHHEAD") {
        iss >> name >> arg1;
        ForwardList* fl = findForwardList(name.c_str());
        if (!fl && forwardListCount < MAX_STRUCTURES) {
            fl = &forwardLists[forwardListCount++];
            fl->setName(name.c_str());
            fl->create(arg1);
            std::cout << "Создан новый односвязный список: " << name << "\n";
        } else if (fl) {
            fl->addToBeginning(arg1);
        }
        if (fl) std::cout << arg1 << "\n";
    } else if (cmd == "FPUSHTAIL" || cmd == "FPUSH") {
        iss >> name >> arg1;
        ForwardList* fl = findForwardList(name.c_str());
        if (!fl && forwardListCount < MAX_STRUCTURES) {
            fl = &forwardLists[forwardListCount++];
            fl->setName(name.c_str());
            fl->create(arg1);
            std::cout << "Создан новый односвязный список: " << name << "\n";
        } else if (fl) {
            fl->addToEnd(arg1);
        }
        if (fl) std::cout << arg1 << "\n";
    } else if (cmd == "FPUSHAFTER") {
        iss >> name >> arg1 >> arg2;
        if (auto* fl = findForwardList(name.c_str())) {
            fl->addNode(fl->findNodeByValue(arg1), arg2);
            std::cout << arg2 << "\n";
        }
    } else if (cmd == "FPUSHBEFORE") {
        iss >> name >> arg1 >> arg2;
        if (auto* fl = findForwardList(name.c_str())) {
            fl->addBeforeNode(fl->findNodeByValue(arg1), arg2);
            std::cout << arg2 << "\n";
        }
    } else if (cmd == "FDELVALUE") {
        iss >> name >> arg1;
        if (auto* fl = findForwardList(name.c_str())) {
            if (fl->deleteByValue(arg1)) std::cout << "Удален элемент " << arg1 << "\n";
        }
    } else if (cmd == "FDELAFTER") {
        iss >> name >> arg1;
        if (auto* fl = findForwardList(name.c_str())) {
            fl->deleteAfterNode(fl->findNodeByValue(arg1));
            std::cout << "Удален элемент после " << arg1 << "\n";
        }
    } else if (cmd == "FDELBEFORE") {
        iss >> name >> arg1;
        if (auto* fl = findForwardList(name.c_str())) {
            fl->deleteBeforeNode(fl->findNodeByValue(arg1));
            std::cout << "Удален элемент до " << arg1 << "\n";
        }
    } else if (cmd == "FFIND") {
        iss >> name >> arg1;
        if (auto* fl = findForwardList(name.c_str()))
            std::cout << (fl->findNodeByValue(arg1) ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "FGET") {
        iss >> name;
        if (auto* fl = findForwardList(name.c_str())) {
            if (fl->getFirst()) std::cout << fl->getFirst()->key << "\n";
        }
    }

    // --- 3. Двусвязный список (L) ---
    else if (cmd == "LPUSHHEAD") {
        iss >> name >> arg1;
        DoubleList* dl = findDoubleList(name.c_str());
        if (!dl && doubleListCount < MAX_STRUCTURES) {
            dl = &doubleLists[doubleListCount++];
            dl->setName(name.c_str());
            dl->create(arg1);
            std::cout << "Создан новый двусвязный список: " << name << "\n";
        } else if (dl) {
            dl->addToBeginning(arg1);
        }
        if (dl) std::cout << arg1 << "\n";
    } else if (cmd == "LPUSHTAIL" || cmd == "LPUSH") {
        iss >> name >> arg1;
        DoubleList* dl = findDoubleList(name.c_str());
        if (!dl && doubleListCount < MAX_STRUCTURES) {
            dl = &doubleLists[doubleListCount++];
            dl->setName(name.c_str());
            dl->create(arg1);
            std::cout << "Создан новый двусвязный список: " << name << "\n";
        } else if (dl) {
            dl->addToEnd(arg1);
        }
        if (dl) std::cout << arg1 << "\n";
    } else if (cmd == "LPUSHAFTER") {
        iss >> name >> arg1 >> arg2;
        if (auto* dl = findDoubleList(name.c_str())) {
            dl->addAfterNode(dl->findNodeByValue(arg1), arg2);
            std::cout << arg2 << "\n";
        }
    } else if (cmd == "LPUSHBEFORE") {
        iss >> name >> arg1 >> arg2;
        if (auto* dl = findDoubleList(name.c_str())) {
            dl->addBeforeNode(dl->findNodeByValue(arg1), arg2);
            std::cout << arg2 << "\n";
        }
    } else if (cmd == "LDELVALUE") {
        iss >> name >> arg1;
        if (auto* dl = findDoubleList(name.c_str())) {
            if (dl->deleteByValue(arg1)) std::cout << "Удален элемент " << arg1 << "\n";
        }
    } else if (cmd == "LDELAFTER") {
        iss >> name >> arg1;
        if (auto* dl = findDoubleList(name.c_str())) {
            dl->deleteAfterNode(dl->findNodeByValue(arg1));
            std::cout << "Удален элемент после " << arg1 << "\n";
        }
    } else if (cmd == "LDELBEFORE") {
        iss >> name >> arg1;
        if (auto* dl = findDoubleList(name.c_str())) {
            dl->deleteBeforeNode(dl->findNodeByValue(arg1));
            std::cout << "Удален элемент до " << arg1 << "\n";
        }
    } else if (cmd == "LFIND") {
        iss >> name >> arg1;
        if (auto* dl = findDoubleList(name.c_str()))
            std::cout << (dl->findNodeByValue(arg1) ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "LGET") {
        iss >> name;
        if (auto* dl = findDoubleList(name.c_str())) {
            if (dl->getFirst()) std::cout << dl->getFirst()->key << "\n";
        }
    }

    // --- 4. Стек (S) ---
    else if (cmd == "SPUSH") {
        iss >> name >> arg1;
        Stack* st = findStack(name.c_str());
        if (!st && stackCount < MAX_STRUCTURES) {
            st = &stacks[stackCount++];
            st->setName(name.c_str());
            std::cout << "Создан новый стек: " << name << "\n";
        }
        if (st) { st->push(arg1); std::cout << arg1 << "\n"; }
    } else if (cmd == "SPOP") {
        iss >> name;
        if (auto* st = findStack(name.c_str()))
            std::cout << "Извлечен элемент: " << st->pop() << "\n";
    } else if (cmd == "SGET") {
        iss >> name;
        if (auto* st = findStack(name.c_str())) std::cout << st->peek() << "\n";
    }

    // --- 5. Очередь (Q) ---
    else if (cmd == "QPUSH") {
        iss >> name >> arg1;
        Queue* q = findQueue(name.c_str());
        if (!q && queueCount < MAX_STRUCTURES) {
            q = &queues[queueCount++];
            q->setName(name.c_str());
            std::cout << "Создана новая очередь: " << name << "\n";
        }
        if (q) { q->enqueue(arg1); std::cout << arg1 << "\n"; }
    } else if (cmd == "QPOP") {
        iss >> name;
        if (auto* q = findQueue(name.c_str()))
            std::cout << "Извлечен элемент: " << q->dequeue() << "\n";
    } else if (cmd == "QGET") {
        iss >> name;
        if (auto* q = findQueue(name.c_str())) std::cout << q->peek() << "\n";
    }

    // --- 6. АВЛ-дерево (T) ---
    else if (cmd == "TINSERT") {
        iss >> name >> arg1;
        AVLTree* t = findTree(name.c_str());
        if (!t && treeCount < MAX_STRUCTURES) {
            t = &trees[treeCount++];
            t->setName(name.c_str());
            std::cout << "Создано новое АВЛ-дерево: " << name << "\n";
        }
        if (t) { t->insert(std::stoi(arg1)); std::cout << arg1 << "\n"; }
    } else if (cmd == "TDEL" || cmd == "TDELETE") {
        iss >> name >> arg1;
        if (auto* t = findTree(name.c_str())) {
            if (t->remove(std::stoi(arg1))) std::cout << "Удален элемент " << arg1 << "\n";
        }
    } else if (cmd == "TSEARCH") {
        iss >> name >> arg1;
        if (auto* t = findTree(name.c_str()))
            std::cout << (t->search(std::stoi(arg1)) ? "TRUE" : "FALSE") << "\n";
    }

    // --- 7. Хеш-таблицы (H - цепочки, OH - двойное хеширование) ---
    else if (cmd == "HINSERT") {
        iss >> name >> arg1;
        ChainHashTable* ht = findChainTable(name.c_str());
        if (!ht && chainTableCount < MAX_STRUCTURES) {
            ht = &chainTables[chainTableCount++];
            ht->setName(name.c_str());
        }
        if (ht) { ht->insert(arg1.c_str()); std::cout << arg1 << "\n"; }
    } else if (cmd == "HSEARCH") {
        iss >> name >> arg1;
        if (auto* ht = findChainTable(name.c_str()))
            std::cout << (ht->contains(arg1.c_str()) ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "HDEL") {
        iss >> name >> arg1;
        if (auto* ht = findChainTable(name.c_str())) {
            if (ht->remove(arg1.c_str())) std::cout << "Удален ключ " << arg1 << "\n";
        }
    } else if (cmd == "OHINSERT") {
        iss >> name >> arg1;
        OpenHashTable* oht = findOpenTable(name.c_str());
        if (!oht && openTableCount < MAX_STRUCTURES) {
            oht = &openTables[openTableCount++];
            oht->setName(name.c_str());
        }
        if (oht) { oht->insert(arg1.c_str()); std::cout << arg1 << "\n"; }
    } else if (cmd == "OHSEARCH") {
        iss >> name >> arg1;
        if (auto* oht = findOpenTable(name.c_str()))
            std::cout << (oht->contains(arg1.c_str()) ? "TRUE" : "FALSE") << "\n";
    } else if (cmd == "OHDEL") {
        iss >> name >> arg1;
        if (auto* oht = findOpenTable(name.c_str())) {
            if (oht->remove(arg1.c_str())) std::cout << "Удален ключ " << arg1 << "\n";
        }
    }

    // --- 8. Вывод (PRINT) ---
    else if (cmd == "PRINT") {
        iss >> name;
        if (name.empty()) {
            for (int i = 0; i < arrayCount; ++i) arrays[i].print();
            for (int i = 0; i < forwardListCount; ++i) forwardLists[i].print();
            for (int i = 0; i < doubleListCount; ++i) doubleLists[i].print();
            for (int i = 0; i < stackCount; ++i) stacks[i].print();
            for (int i = 0; i < queueCount; ++i) queues[i].print();
            for (int i = 0; i < treeCount; ++i) trees[i].print();
            for (int i = 0; i < chainTableCount; ++i) chainTables[i].print();
            for (int i = 0; i < openTableCount; ++i) openTables[i].print();
        } else {
            if (auto* a = findArray(name.c_str())) a->print();
            else if (auto* f = findForwardList(name.c_str())) f->print();
            else if (auto* d = findDoubleList(name.c_str())) d->print();
            else if (auto* s = findStack(name.c_str())) s->print();
            else if (auto* q = findQueue(name.c_str())) q->print();
            else if (auto* t = findTree(name.c_str())) t->print();
            else if (auto* h = findChainTable(name.c_str())) h->print();
            else if (auto* o = findOpenTable(name.c_str())) o->print();
        }
    } else {
        std::cout << "Неизвестная команда: " << cmd << "\n";
    }
}

void Database::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << arrayCount << "\n";
    for (int i = 0; i < arrayCount; ++i) arrays[i].save(file);

    file << forwardListCount << "\n";
    for (int i = 0; i < forwardListCount; ++i) forwardLists[i].save(file);

    file << doubleListCount << "\n";
    for (int i = 0; i < doubleListCount; ++i) doubleLists[i].save(file);

    file << stackCount << "\n";
    for (int i = 0; i < stackCount; ++i) stacks[i].save(file);

    file << queueCount << "\n";
    for (int i = 0; i < queueCount; ++i) queues[i].save(file);

    file << treeCount << "\n";
    for (int i = 0; i < treeCount; ++i) trees[i].save(file);

    file << chainTableCount << "\n";
    for (int i = 0; i < chainTableCount; ++i) chainTables[i].save(file);

    file << openTableCount << "\n";
    for (int i = 0; i < openTableCount; ++i) openTables[i].save(file);
}

void Database::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Файл не найден, будет создан новый: " << filename << "\n";
        return;
    }
    destroy();

    if (file >> arrayCount)
        for (int i = 0; i < arrayCount; ++i) arrays[i].load(file);
    if (file >> forwardListCount)
        for (int i = 0; i < forwardListCount; ++i) forwardLists[i].load(file);
    if (file >> doubleListCount)
        for (int i = 0; i < doubleListCount; ++i) doubleLists[i].load(file);
    if (file >> stackCount)
        for (int i = 0; i < stackCount; ++i) stacks[i].load(file);
    if (file >> queueCount)
        for (int i = 0; i < queueCount; ++i) queues[i].load(file);
    if (file >> treeCount)
        for (int i = 0; i < treeCount; ++i) trees[i].load(file);
    if (file >> chainTableCount)
        for (int i = 0; i < chainTableCount; ++i) chainTables[i].load(file);
    if (file >> openTableCount)
        for (int i = 0; i < openTableCount; ++i) openTables[i].load(file);
}
