#ifndef SOCIALNET_H
#define SOCIALNET_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "HashMap.h"

using namespace std;

class PostTree; // forward declaration


struct User {
    string username;
    User* next; 
    vector<User*> friends;
    PostTree* posts;

    User(const string& name) : username(name), next(nullptr), posts(nullptr) {}
};


class SocialNetwork {
private:
    HashMap users;
    
    string toLower(const string& str);
    vector<string> bfs(User* start, User* end);
    
public:
    SocialNetwork();
    ~SocialNetwork();
    
    void addUser(string username);
    void addFriend(string username1, string username2);
    void listFriends(string username);
    void suggestFriends(string username, int n);
    void degreesOfSeparation(string username1, string username2);
    void addPost(const string& username, const string& content);
    void outputPosts(string username, int n);
    
    void processCommand(string command);
};

#endif