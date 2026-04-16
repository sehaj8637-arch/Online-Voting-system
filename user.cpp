#include <iostream>
using namespace std;

class User {
public:
    string username;
    string password;
    bool hasVoted;

    User(string u = "", string p = "", bool v = false) {
        username = u;
        password = p;
        hasVoted = v;
    }
};