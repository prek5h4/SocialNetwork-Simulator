
# SocialNet Simulator

A command-line social network backend simulator implementing AVL Trees and Graphs for managing users, friendships, and posts.

## Overview

SocialNet simulates a social network where users are vertices in an undirected graph, edges represent friendships, and posts are stored in AVL trees sorted by creation time.

## Files

- `main.cpp` - Entry point and command parser
- `SocialNet.cpp` / `SocialNet.h` - Social network implementation
- `PostTree.cpp` / `PostTree.h` - AVL Tree for posts
- `HashMap.cpp` / `HashMap.h` - Username-to-user mapping

## Compilation
```bash
g++ -std=c++11 -o socialnet main.cpp SocialNet.cpp PostTree.cpp HashMap.cpp
```

## Running
```bash
./socialnet
```

Enter commands via stdin interactively.

## Commands

### Social Network Operations

**ADD USER `<username>`**
- Adds a new user to the network

**ADD FRIEND `<username1>` `<username2>`**
- Creates a bidirectional friendship

**LIST FRIENDS `<username>`**
- Lists friends alphabetically

**SUGGEST FRIENDS `<username>` `<N>`**
- Recommends up to N friends based on mutual connections

**DEGREES OF SEPARATION `<username1>` `<username2>`**
- Returns shortest path length between users (-1 if no path)

### Content Operations

**ADD POST `<username>` `"<post content>"`**
- Adds a post (content must be in quotes)

**OUTPUT POSTS `<username>` `<N>`**
- Shows N most recent posts (use -1 for all posts)

## Example
```
ADD USER alice
ADD USER bob
ADD FRIEND alice bob
ADD POST alice "Hello world!"
LIST FRIENDS alice
OUTPUT POSTS alice -1
SUGGEST FRIENDS alice 3
DEGREES OF SEPARATION alice bob
```

## Notes

- Usernames and post content are case-insensitive
- Post content must be enclosed in double quotes
- Commands are entered one per line

## Data Structures

- **Graph:** Social network representation (adjacency list)
- **AVL Tree:** Post storage sorted by timestamp
- **Hash Map:** O(1) username lookup

## Author

Preksha Rathal

