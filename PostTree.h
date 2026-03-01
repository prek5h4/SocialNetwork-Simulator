
#ifndef POSTTREE_H
#define POSTTREE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// AVL Tree node for posts
struct PostNode {
    string content;
    long long timestamp;
    PostNode* left;
    PostNode* right;
    int height;
    
    PostNode(string c, long long t) : content(c), timestamp(t), left(nullptr), right(nullptr), height(1) {}
};

// AVL Tree class
class PostTree {
private:
    PostNode* root;
public:    
    int getHeight(PostNode* node);
    int getBalance(PostNode* node);
    PostNode* rotateRight(PostNode* y);
    PostNode* rotateLeft(PostNode* x);
    PostNode* insert(PostNode* node, string content, long long timestamp);
    void inorderTraversal(PostNode* node, vector<pair<long long, string>>& posts);
    void deleteTree(PostNode* node);
    
    PostTree();
    ~PostTree();
    void addPost(string content, long long timestamp);
    vector<string> getRecentPosts(int n);
};

#endif