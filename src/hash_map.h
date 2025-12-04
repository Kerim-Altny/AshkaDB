#ifndef HASH_MAP_H
#define HASH_MAP_H
#include <string>

struct Node
{
    std::string key;
    std::string value;
    Node *next;
    Node(std::string k, std::string v) : key(k), value(v), next(nullptr) {}
};

class HashMap
{
private:
    Node **table;
    int capacity;
    int size;
    int hashFunction(const std::string &key);
    void rehash();

public:
    HashMap(int cap = 100);
    ~HashMap();

    void insert(const std::string &key, const std::string &value);
    bool get(const std::string &key, std::string &value);
    bool remove(const std::string &key);
    void saveToFile(const std::string &filename);
    void loadFromFile(const std::string &filename);
    std::string getAllData();
};

#endif