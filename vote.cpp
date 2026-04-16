#include <iostream>
using namespace std;

class Candidate {
public:
    string name;
    int votes;

    Candidate(string n = "") {
        name = n;
        votes = 0;
    }
};