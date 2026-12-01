//объявление узла и класса
#ifndef FORWARDLIST_H
#define FORWARDLIST_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <stdexcept>

// Структура узла для односвязного списка 
struct Node {
    std::string key; 
    Node* next;      

    // Конструктор узла: записывает значение и обнуляет указатель на следующий элемент
    explicit Node(const std::string& k) : key(k), next(nullptr) {}
};

// Класс «Односвязный список» 
class ForwardList {
private:
    Node* head;     
    char name[20];  

public:
    // Конструктор и деструктор
    ForwardList();
    ~ForwardList();

    // Управление именем структуры
    void setName(const char* n);
    const char* getName() const;

    // Методы создания и добавления элементов
    void create(const std::string& keyBegin);                       
    void addNode(Node* targetNode, const std::string& key);      
    void addToEnd(const std::string& key);                         
    void addToBeginning(const std::string& key);                    
    void addBeforeNode(Node* targetNode, const std::string& key); 

    // Методы удаления элементов
    void deleteAfterNode(Node* targetNode);                        
    void deleteHead();                                              
    void deleteTail();                                              
    void deleteBeforeNode(Node* targetNode);                       
    bool deleteByValue(const std::string& value);                 

    // Поиск, доступ к голове и вывод
    Node* findNodeByValue(const std::string& value) const;         
    void print() const;                                            
    Node* getFirst() const;                                        

    // Текстовая сериализация и десериализация в файловый поток
    void save(std::ofstream& file) const;
    void load(std::ifstream& file);
};

#endif