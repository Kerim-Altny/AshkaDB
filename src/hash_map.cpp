#include "hash_map.h"
#include <iostream>
#include <fstream>
#include <cstdint> 


HashMap::HashMap(int cap)
{
    capacity = cap;
    size = 0;
    table = new Node *[capacity];
    for (int i = 0; i < capacity; i++)
    {
        table[i] = nullptr;
    }
}


HashMap::~HashMap()
{
    for (int i = 0; i < capacity; i++)
    {
        Node *current = table[i];
        while (current != nullptr)
        {
            Node *toDelete = current;
            current = current->next;
            delete toDelete;
        }
    }
    delete[] table;
}


int HashMap::hashFunction(const std::string &key)
{
   uint32_t hash = 2166136261u; 
   
    for (char c : key) {
       
        hash ^= (uint8_t)c;
       
        hash *= 16777619u;
    }


    return hash % capacity;
}


void HashMap::insert(const std::string &key, const std::string &value)
{
    if ((float)size / capacity >= 0.75)
    {
        std::cout << "[INFO] Load factor threshold reached. Rehashing... (" 
              << capacity << " -> " << capacity * 2 << ")" << std::endl;
        rehash();
    }
    int index = hashFunction(key);
    Node *current = table[index];


    while (current != nullptr)
    {
        if (current->key == key)
        {
            current->value = value;
            return;
        }
        current = current->next;
    }

    
    Node *newNode = new Node(key, value);

    newNode->next = table[index];
    table[index] = newNode;

    size++;
}

bool HashMap::get(const std::string &key, std::string &value)
{
    int index = hashFunction(key);
    Node *current = table[index];

    while (current != nullptr)
    {
        if (current->key == key)
        {
            value = current->value;
            return true;
        }
        current = current->next;
    }
    return false;
}
bool HashMap::remove(const std::string &key)
{
    int index = hashFunction(key);
    Node *current = table[index];
    Node *prev = nullptr;

    while (current != nullptr)
    {
        if (current->key == key)
        {
            if (prev == nullptr)
            {
                table[index] = current->next;
            }
            else
            {
                prev->next = current->next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

std::string HashMap::getAllData() {
    std::string result = "";
    int count = 0;
    
    for (int i = 0; i < capacity; i++) {
        Node* current = table[i];
        while (current != nullptr) {

            result += current->key + " : " + current->value + "\n";
            current = current->next;
            count++;
        }
    }
    
   
    if (count == 0) return ""; 
    return result;
}

void HashMap::rehash()
{
  
    int oldCapacity = capacity;
    Node **oldTable = table;
    capacity *= 2;
    table = new Node *[capacity];
    for (int i = 0; i < capacity; i++)
    {
        table[i] = nullptr;
    }
    for (int i = 0; i < oldCapacity; i++)
    {
        Node *current = oldTable[i];
        while (current != nullptr)
        {
            Node *nextNode = current->next;
            int newIndex = hashFunction(current->key);
            current->next = table[newIndex];
            table[newIndex] = current;
            current = nextNode;
        }
    }
    delete[] oldTable;
}
void HashMap::saveToFile(const std::string &filename)
{
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile)
    {
        std::cerr << "[ERROR] Could not open file for writing: " << filename << std::endl;
        return;
    }

    outFile.write(reinterpret_cast<char *>(&capacity), sizeof(capacity));
    outFile.write(reinterpret_cast<char *>(&size), sizeof(size));

    for (int i = 0; i < capacity; i++)
    {
        Node *current = table[i];
        while (current != nullptr)
        {
            size_t keySize = current->key.size();
            size_t valueSize = current->value.size();

            outFile.write(reinterpret_cast<char *>(&keySize), sizeof(keySize));
            outFile.write(current->key.c_str(), keySize);
            outFile.write(reinterpret_cast<char *>(&valueSize), sizeof(valueSize));
            outFile.write(current->value.c_str(), valueSize);

            current = current->next;
        }
    }

    outFile.close();
    std::cout << "[INFO] Database snapshot saved (Binary Format)." << std::endl;
}
void HashMap::loadFromFile(const std::string &filename)
{
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile)
    {
        std::cerr <<"[WARNING] No save file found. Starting fresh." << filename << std::endl;
        return;
    }

    int savedCapacity;
    int savedSize;

    inFile.read(reinterpret_cast<char *>(&savedCapacity), sizeof(savedCapacity));
    inFile.read(reinterpret_cast<char *>(&savedSize), sizeof(savedSize));

    for (int i = 0; i < savedSize; i++)
    {
        size_t keySize;
        inFile.read(reinterpret_cast<char *>(&keySize), sizeof(keySize));
        std::string key(keySize, ' ');
        inFile.read(&key[0], keySize);

        size_t valueSize;
        inFile.read(reinterpret_cast<char *>(&valueSize), sizeof(valueSize));
        std::string value(valueSize, ' ');
        inFile.read(&value[0], valueSize);

        insert(key, value);
    }

    inFile.close();
    std::cout << "[INFO] Data loaded from Binary file." << std::endl;
}

