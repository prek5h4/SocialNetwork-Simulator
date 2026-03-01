
#include "SocialNet.h"
#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main(){
    SocialNetwork sn;
    string line;
    while (getline(cin, line)) {
        sn.processCommand(line);
    }
    return 0;
}