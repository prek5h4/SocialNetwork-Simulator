#include "SocialNet.h"
#include <string>
#include <ctime>
#include <vector>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <sstream>
#include <algorithm>
#include "PostTree.h" // Need PostTree definition for User::posts
using namespace std;

SocialNetwork::SocialNetwork() : users(10) {}

SocialNetwork::~SocialNetwork() {
    for (int i = 0; i < users.get_size(); i++) {
        Node* curr = users.map[i];
        while (curr) {
            Node* next = curr->next;
            // The actual User object is pointed to by curr->value
            User* user = static_cast<User*>(curr->value); 
            delete user->posts; // Also delete the user's PostTree
            delete user; // Delete the dynamically allocated User
            delete curr; // Delete the HashMap Node
            curr = next;
        }
    }
}

string SocialNetwork::toLower(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        // Simple toLower, corrected to be robust for all ASCII
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] + ('a' - 'A');
        }
    }
    return result;
}

void SocialNetwork::addUser(string username) {
    string usern = toLower(username);
    // users.get() correctly returns void* (which is User*) or nullptr
    if (users.get(usern)) { 
        cout << "User already exists.\n";
        return;
    }
    User* a = new User(usern);
    // Cast User* to void* for storage in HashMap
    users.push(usern, static_cast<void*>(a)); 
    cout << "User '" << usern << "' added to the network.\n";
}

void SocialNetwork::addFriend(string username1, string username2) {
    string user1 = toLower(username1);
    string user2 = toLower(username2);
    if (user1 == user2) {
        cout << "Cannot friend oneself.\n";
        return;
    }

    // === CORRECTED SECTION ===
    // users.get() returns a void* pointing to the User, not a Node*
    void* val1 = users.get(user1);
    void* val2 = users.get(user2);

    if (!val1 || !val2) {
        cout << "One or both users do not exist.\n";
        return;
    }
    // Cast the void* values directly to User*
    User* u1 = static_cast<User*>(val1);
    User* u2 = static_cast<User*>(val2);
    // === END CORRECTION ===
    
    for (size_t i = 0; i < u1->friends.size(); i++) {
        User* friendPtr = u1->friends[i];
        if (friendPtr && friendPtr->username == user2) {
            cout << user1 << " and " << user2 << " are already friends.\n";
            return;
        }
    }
    u1->friends.push_back(u2);
    u2->friends.push_back(u1);
    cout << user1 << " and " << user2 << " are now friends.\n";
}

void SocialNetwork::listFriends(string username) {
    string usern = toLower(username);
    
    // === CORRECTED SECTION ===
    void* val = users.get(usern);
    if (!val) {
        cout << "User does not exist.\n";
        return;
    }
    User* user = static_cast<User*>(val);
    // === END CORRECTION ===

    cout << "Friends of " << usern << ":\n";
    // Sort friends alphabetically for consistent output
    vector<string> friendNames;
    for (User* friendPtr : user->friends) {
        if (friendPtr) {
            friendNames.push_back(friendPtr->username);
        }
    }
    sort(friendNames.begin(), friendNames.end());
    for (const string& name : friendNames) {
         cout << "- " << name << "\n";
    }
}

void SocialNetwork::addPost(const string& username, const string& content) {
    string usern = toLower(username);
    
    // === CORRECTED SECTION ===
    void* val = users.get(usern);
    if (!val) {
        cout << "User does not exist.\n";
        return;
    }
    User* usr = static_cast<User*>(val);
    // === END CORRECTION ===
    
    // Check and create PostTree if it doesn't exist
    if (!usr->posts) usr->posts = new PostTree();
    
    std::time_t now;
    std::time(&now);
    usr->posts->addPost(content, static_cast<long long>(now));
    cout << "Post added for user " << usern << ".\n";
}

void SocialNetwork::outputPosts(string username, int n) {
    string usern = toLower(username);
    
    // === CORRECTED SECTION ===
    void* val = users.get(usern);
    if (!val) {
        cout << "User does not exist.\n";
        return;
    }
    User* user = static_cast<User*>(val);
    // === END CORRECTION ===
    
    if (!user->posts) {
        cout << "Recent posts for " << usern << ":\n";
        return;
    }

    // Handle case where n might be -1 or very large
    int numToGet = n;
    if (n == -1) { 
        // A simple large number, as PostTree doesn't store its size
        numToGet = 1000000; 
    }

    vector<string> recentPosts = user->posts->getRecentPosts(numToGet);
    cout << "Recent posts for " << usern << ":\n";
    for (const string& post : recentPosts) {
        cout << "- " << post << "\n";
    }
}

// BFS implementation remains logically correct
vector<string> SocialNetwork::bfs(User* start, User* end) {
    if (!start || !end) return {};
    if (start == end) return {start->username};
    
    queue<User*> q;
    unordered_map<User*, User*> parent;
    unordered_set<User*> visited;
    
    q.push(start);
    visited.insert(start);
    parent[start] = nullptr;
    
    while (!q.empty()) {
        User* curr = q.front();
        q.pop();
        
        if (curr == end) {
            vector<string> path;
            User* node = end;
            while (node) {
                path.push_back(node->username);
                node = parent[node];
            }
            reverse(path.begin(), path.end());
            return path;
        }
        
        for (User* friendPtr : curr->friends) {
            if (friendPtr && visited.find(friendPtr) == visited.end()) {
                visited.insert(friendPtr);
                parent[friendPtr] = curr;
                q.push(friendPtr);
            }
        }
    }
    
    return {};
}

void SocialNetwork::degreesOfSeparation(string username1, string username2) {
    string user1 = toLower(username1);
    string user2 = toLower(username2);
    
    // === CORRECTED SECTION ===
    void* val1 = users.get(user1);
    void* val2 = users.get(user2);
    
    if (!val1 || !val2) {
        cout << "One or both users do not exist.\n";
        return;
    }

    User* u1 = static_cast<User*>(val1);
    User* u2 = static_cast<User*>(val2);
    // === END CORRECTION ===

    vector<string> path = bfs(u1, u2);
    
    if (path.empty()) {
        cout << "No connection between " << user1 << " and " << user2 << ".\n";
    } else if (path.size() == 1) {
         cout << "Degrees of separation between " << user1 << " and " << user2 << ": 0\n";
    } else {
        cout << "Degrees of separation between " << user1 << " and " << user2 << ": " << (path.size() - 1) << "\n";
        cout << "Path: ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << "\n";
    }
}

void SocialNetwork::suggestFriends(string username, int n) {
    string usern = toLower(username);
    
    // === CORRECTED SECTION ===
    void* val = users.get(usern);
    
    if (!val) {
        cout << "User does not exist.\n";
        return;
    }

    User* user = static_cast<User*>(val);
    // === END CORRECTION ===

    unordered_map<User*, int> mutualCount;
    unordered_set<User*> directFriends;
    
    for (User* friendPtr : user->friends) {
        if (friendPtr) {
            directFriends.insert(friendPtr);
        }
    }
    
    for (User* friendPtr : user->friends) {
        if (friendPtr) {
            for (User* fof : friendPtr->friends) {
                // Check if 'fof' is not the user themselves AND not already a direct friend
                if (fof && fof != user && directFriends.find(fof) == directFriends.end()) {
                    mutualCount[fof]++;
                }
            }
        }
    }
    
    vector<pair<int, string>> suggestions;
    for (auto& p : mutualCount) {
        suggestions.push_back({p.second, p.first->username});
    }
    
    // Sort by mutual friends (desc) then username (asc)
    sort(suggestions.begin(), suggestions.end(), [](const pair<int, string>& a, const pair<int, string>& b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });
    
    cout << "Friend suggestions for " << usern << ":\n";
    int count = 0;
    for (auto& s : suggestions) {
        if (count >= n) break;
        cout << "- " << s.second << " (" << s.first << " mutual friends)\n";
        count++;
    }
    
    if (suggestions.empty()) {
        cout << "No suggestions available.\n";
    }
}

// Restored original processCommand function 
void SocialNetwork::processCommand(string command) {
    istringstream iss(command);
    string cmd;
    iss >> cmd;
    
    if (cmd == "addUser") {
        string username;
        iss >> username;
        addUser(username);
    } else if (cmd == "addFriend") {
        string user1, user2;
        iss >> user1 >> user2;
        addFriend(user1, user2);
    } else if (cmd == "listFriends") {
        string username;
        iss >> username;
        listFriends(username);
    } else if (cmd == "suggestFriends") {
        string username;
        int n;
        iss >> username >> n;
        suggestFriends(username, n);
    } else if (cmd == "degreesOfSeparation") {
        string user1, user2;
        iss >> user1 >> user2;
        degreesOfSeparation(user1, user2);
    } else if (cmd == "addPost") {
        string username;
        iss >> username;
        string content;
        getline(iss, content);
        if (!content.empty() && content[0] == ' ') content = content.substr(1);
        addPost(username, content);
    } else if (cmd == "outputPosts") {
        string username;
        int n;
        iss >> username >> n;
        outputPosts(username, n);
    } else {
        cout << "Unknown command.\n";
    }
}