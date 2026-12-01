//реализация АВЛ-дерева
#include "tree.h"

// Конструктор: инициализирует пустое АВЛ-дерево и обнуляет его имя
AVLTree::AVLTree() : root(nullptr) {
    name[0] = '\0';
}

// Деструктор: освобождает память 
AVLTree::~AVLTree() {
    destroy();
}

// Устанавливает строковое имя дерева 
void AVLTree::setName(const char* n) {
    std::strncpy(name, n, 19);
    name[19] = '\0';
}

// Возвращает текущее имя дерева
const char* AVLTree::getName() const {
    return name;
}

// Приводит дерево в пустое состояние
void AVLTree::create() {
    destroy();
}

// Полностью очищает дерево и обнуляет указатель на корень
void AVLTree::destroy() {
    freeTree(root);
    root = nullptr;
}

// Рекурсивно удаляет все узлы поддерева (обратный обход: левое, правое, корень)
void AVLTree::freeTree(TNode* node) {
    if (node == nullptr) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

// Безопасно возвращает высоту узла 
int AVLTree::getHeight(TNode* node) const {
    return (node == nullptr) ? 0 : node->height;
}

// Вычисляет фактор баланса узла 
int AVLTree::getBalance(TNode* node) const {
    return (node == nullptr) ? 0 : getHeight(node->left) - getHeight(node->right);
}

// Выполняет малый правый поворот вокруг узла y для восстановления баланса
TNode* AVLTree::rightRotate(TNode* y) {
    TNode* x = y->left;
    TNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Выполняет малый левый поворот вокруг узла x для восстановления баланса
TNode* AVLTree::leftRotate(TNode* x) {
    TNode* y = x->right;
    TNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Рекурсивно вставляет ключ в поддерево и балансирует его с помощью 4 видов поворотов
TNode* AVLTree::insertNode(TNode* node, int key) {
    if (node == nullptr) {
        return new TNode(key);
    }

    if (key < node->key) {
        node->left = insertNode(node->left, key);
    } else if (key > node->key) {
        node->right = insertNode(node->right, key);
    } else {
        return node;
    }

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // Left Left
    if (balance > 1 && key < node->left->key) {
        return rightRotate(node);
    }
    // Right Right
    if (balance < -1 && key > node->right->key) {
        return leftRotate(node);
    }
    // Left Right
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    // Right Left
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Публичный метод вставки ключа key в АВЛ-дерево за O(log n)
void AVLTree::insert(int key) {
    root = insertNode(root, key);
}

// Находит узел с минимальным ключом в поддереве (крайний левый узел)
TNode* AVLTree::minValueNode(TNode* node) const {
    TNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// Рекурсивно удаляет узел с ключом key из поддерева и восстанавливает балансировку
TNode* AVLTree::removeNode(TNode* node, int key, bool& removed) {
    if (node == nullptr) return node;

    if (key < node->key) {
        node->left = removeNode(node->left, key, removed);
    } else if (key > node->key) {
        node->right = removeNode(node->right, key, removed);
    } else {
        removed = true;
        if ((node->left == nullptr) || (node->right == nullptr)) {
            TNode* temp = node->left ? node->left : node->right;
            if (temp == nullptr) {
                temp = node;
                node = nullptr;
            } else {
                *node = *temp;
            }
            delete temp;
        } else {
            TNode* temp = minValueNode(node->right);
            node->key = temp->key;
            bool dummy = false;
            node->right = removeNode(node->right, temp->key, dummy);
        }
    }

    if (node == nullptr) return node;

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // Left Left
    if (balance > 1 && getBalance(node->left) >= 0) {
        return rightRotate(node);
    }
    // Left Right
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    // Right Right
    if (balance < -1 && getBalance(node->right) <= 0) {
        return leftRotate(node);
    }
    // Right Left
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Публичный метод удаления ключа key из дерева (возвращает true, если узел был найден и удалён)
bool AVLTree::remove(int key) {
    bool removed = false;
    root = removeNode(root, key, removed);
    return removed;
}

// Рекурсивно ищет узел с ключом key в поддереве
TNode* AVLTree::searchNode(TNode* node, int key) const {
    if (node == nullptr || node->key == key) return node;
    if (key < node->key) return searchNode(node->left, key);
    return searchNode(node->right, key);
}

// Проверяет наличие ключа key в АВЛ-дереве за O(log n)
bool AVLTree::search(int key) const {
    return searchNode(root, key) != nullptr;
}

// Возвращает указатель на корневой узел дерева
TNode* AVLTree::getRoot() const {
    return root;
}

// Рекурсивно подсчитывает общее количество узлов в поддереве
void AVLTree::countNodes(TNode* node, int& count) const {
    if (node == nullptr) return;
    count++;
    countNodes(node->left, count);
    countNodes(node->right, count);
}

// Возвращает общее количество узлов в дереве
int AVLTree::getCount() const {
    int count = 0;
    countNodes(root, count);
    return count;
}

// Рекурсивно выводит поддерево в консоль в горизонтальном виде с указанием высоты каждого узла
void AVLTree::printHorizontal(TNode* node, int level) const {
    if (node == nullptr) return;
    printHorizontal(node->right, level + 1);
    for (int i = 0; i < level; i++) std::cout << "    ";
    std::cout << node->key << " (h:" << node->height << ")\n";
    printHorizontal(node->left, level + 1);
}

// Выводит имя дерева и его наглядную горизонтальную структуру в консоль
void AVLTree::print() const {
    if (root == nullptr) {
        std::cout << "Дерево " << name << " пустое\n";
        return;
    }
    std::cout << "АВЛ-дерево " << name << ":\n";
    printHorizontal(root, 0);
}

// Рекурсивно записывает ключи узлов в файл при прямом обходе (pre-order)
void AVLTree::saveNodes(TNode* node, std::ofstream& file) const {
    if (node == nullptr) return;
    file << node->key << " ";
    saveNodes(node->left, file);
    saveNodes(node->right, file);
}

// Сохраняет имя дерева, количество узлов и все ключи в текстовый файловый поток
void AVLTree::save(std::ofstream& file) const {
    int count = getCount();
    file << name << " " << count << " ";
    saveNodes(root, file);
    file << "\n";
}

// Очищает дерево и восстанавливает его структуру из текстового файлового потока
void AVLTree::load(std::ifstream& file) {
    destroy();
    int count = 0;
    if (!(file >> name >> count)) return;
    for (int i = 0; i < count; ++i) {
        int val;
        if (file >> val) {
            insert(val);
        }
    }
}
