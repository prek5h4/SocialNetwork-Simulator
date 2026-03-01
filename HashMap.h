#ifndef HASHMAP_H
#define HASHMAP_H
#include <string>
#include <vector>
using namespace std;

struct Node{
    string key;  
    void* value;
    Node* next;
    Node(const string& k, void* v) : key(k), value(v), next(nullptr) {}  
};

class HashMap{
public:
    vector<Node*> map;
    int size;
    HashMap(int s = 10) : size(s) {  
        map.resize(size, nullptr);
    }
    int hash(const string& key);  
    void push(const string& key, void* val); 
    void* get(const string& key);  
    void remap();
    int get_size();
};
#endif