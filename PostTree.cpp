#include "PostTree.h"
#include <string>
#include <ctime>
#include <sstream>
#include <vector>
using namespace std;

PostTree::PostTree() : root(nullptr) {}

PostTree::~PostTree() {
    deleteTree(root);
}

int PostTree::getHeight(PostNode* node) {
    if(!node) return 0;
    return node->height;
}

int PostTree::getBalance(PostNode* node) {
    if(!node) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

PostNode* PostTree::insert(PostNode* node, string content, long long timestamp){
    if(!node) return new PostNode(content, timestamp);
    
    if(timestamp < node->timestamp) {
        node->left = insert(node->left, content, timestamp);
    } else if(timestamp > node->timestamp) {
        node->right = insert(node->right, content, timestamp);
    } else {
        return node; // Duplicate timestamps are not allowed
    }
    
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    
    int balance = getBalance(node);
    
    // Left Left Case
    if(balance > 1 && timestamp < node->left->timestamp)
        return rotateRight(node);
    
    // Right Right Case
    if(balance < -1 && timestamp > node->right->timestamp)
        return rotateLeft(node);
    
    // Left Right Case
    if(balance > 1 && timestamp > node->left->timestamp) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    // Right Left Case
    if(balance < -1 && timestamp < node->right->timestamp) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    return node;
}

void PostTree::inorderTraversal(PostNode* node, vector<pair<long long, string>>& posts){
    if(!node) return;
    inorderTraversal(node->left, posts);
    posts.push_back({node->timestamp, node->content});
    inorderTraversal(node->right, posts);
}
PostNode* PostTree::rotateRight(PostNode* y) {
    PostNode* x = y->left;
    PostNode* T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    
    return x;
}
PostNode* PostTree::rotateLeft(PostNode* x) {
    PostNode* y = x->right;
    PostNode* T2 = y->left;
    
    y->left = x;
    x->right = T2;
    
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    
    return y;
}
void PostTree::addPost(std::string content, long long timestamp) {
    root = insert(root, content, timestamp);
}
vector<string> PostTree::getRecentPosts(int n) {
    vector<pair<long long, string>> posts;
    inorderTraversal(root, posts);
    
    vector<string> recentPosts;
    int count = 0;
    for(int i = posts.size() - 1; i >= 0 && count < n; --i, ++count) {
        recentPosts.push_back(posts[i].second);
    }
    return recentPosts;
}
void PostTree::deleteTree(PostNode* node) {
    if(!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
