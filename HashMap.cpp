#include "HashMap.h"

int HashMap::hash(const string& key) {
    int hashValue = 0;
    
    for (char c : key) {
        hashValue += c;
    }
    
    // Corrected modulo operation to handle negative hashValue if char is signed
    int id = ((hashValue % size) + size) % size;
    return id;
}

void HashMap::push(const string& key, void* val) {
    int id = hash(key);
    Node* curr = map[id]; // Use Node*
    
    // 1. Check if key exists (Collision check)
    while(curr) {
        if (curr->key == key) {
            curr->value = val; // Overwrite existing value
            return;
        }
        curr = curr->next;
    }
    
    // 2. Insert new Node at the head of the bucket
    Node* newNode = new Node(key, val); // Correctly construct Node
    newNode->next = map[id];
    map[id] = newNode;
    // NOTE: This HashMap does not implement automatic resizing (remap) logic on push.
}

void* HashMap::get(const string& key) {
    int id = hash(key);
    Node* curr = map[id]; // Use Node*
    
    while(curr) {
        if (curr->key == key) {
            return curr->value;  // Return the stored value pointer
        }
        curr = curr->next;
    }
    return nullptr;
}

void HashMap::remap() {
    int oldSize = size; // Use a new variable for old size
    size = size * 2 + 1;
    vector<Node*> newm(size, nullptr); // Use Node*
    
    for (int i = 0; i < oldSize; i++) { // Use oldSize for the loop limit
        Node* curr = map[i]; // Use Node*
        while (curr) {
            Node* nextNode = curr->next; // Use Node*
            int id = hash(curr->key);
            curr->next = newm[id];
            newm[id] = curr;
            curr = nextNode;
        }
    }
    map.swap(newm);
}

int HashMap::get_size() {
    return size;
}