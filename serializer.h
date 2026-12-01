#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <string>
#include "structures/array.h"
#include "structures/ForwardList.h"
#include "structures/DoubleList.h"
#include "structures/stack.h"
#include "structures/queue.h"
#include "structures/tree.h"
#include "structures/HashTable.h"

class Serializer {
public:
    // Текстовый формат созр и загруз
    static void saveArrayText(const DynamicArray& arr, const std::string& filename);
    static void loadArrayText(DynamicArray& arr, const std::string& filename);

    static void saveTreeText(const AVLTree& tree, const std::string& filename);
    static void loadTreeText(AVLTree& tree, const std::string& filename);

    // Бинарный формат
    static void saveArrayBinary(const DynamicArray& arr, const std::string& filename);
    static void loadArrayBinary(DynamicArray& arr, const std::string& filename);

    static void saveTreeBinary(const AVLTree& tree, const std::string& filename);
    static void loadTreeBinary(AVLTree& tree, const std::string& filename);

    static void saveHashBinary(const ChainHashTable& ht, const std::string& filename);
    static void loadHashBinary(ChainHashTable& ht, const std::string& filename);
};

#endif
