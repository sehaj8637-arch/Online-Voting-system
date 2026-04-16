#include <iostream>
#include <vector>
#include <fstream>
#include "user.cpp"
#include "vote.cpp"

using namespace std;

class VotingSystem {
private:
    vector<User> users;
    vector<Candidate> candidates;

public:
    VotingSystem() {
        loadCandidates();
        loadUsers();
    }

    // ---------------- USERS ----------------
    void registerUser() {
        string u, p;
        cout << "Enter username: ";
        cin >> u;
        cout << "Enter password: ";
        cin >> p;

        users.push_back(User(u, p, false));
        saveUsers();
        cout << "Registered Successfully!\n";
    }

    int loginUser() {
        string u, p;
        cout << "Enter username: ";
        cin >> u;
        cout << "Enter password: ";
        cin >> p;

        for (int i = 0; i < users.size(); i++) {
            if (users[i].username == u && users[i].password == p) {
                return i;
            }
        }
        return -1;
    }

    // ---------------- VOTING ----------------
    void vote(int userIndex) {
        if (users[userIndex].hasVoted) {
            cout << "You already voted!\n";
            return;
        }

        cout << "\nCandidates:\n";
        for (int i = 0; i < candidates.size(); i++) {
            cout << i + 1 << ". " << candidates[i].name << endl;
        }

        int choice;
        cout << "Choose candidate: ";
        cin >> choice;

        if (choice < 1 || choice > candidates.size()) {
            cout << "Invalid choice!\n";
            return;
        }

        candidates[choice - 1].votes++;
        users[userIndex].hasVoted = true;

        saveResults();
        saveUsers();

        cout << "Vote cast successfully!\n";
    }

    // ---------------- ADMIN ----------------
    void adminPanel() {
        int ch;
        do {
            cout << "\n--- ADMIN PANEL ---\n";
            cout << "1. Add Candidate\n";
            cout << "2. View Results\n";
            cout << "3. Exit\n";
            cout << "Choice: ";
            cin >> ch;

            if (ch == 1) addCandidate();
            else if (ch == 2) showResults();

        } while (ch != 3);
    }

    void addCandidate() {
        string name;
        cout << "Enter candidate name: ";
        cin >> name;

        candidates.push_back(Candidate(name));
        saveCandidates();

        cout << "Candidate added!\n";
    }

    void showResults() {
        cout << "\n--- RESULTS ---\n";
        for (auto &c : candidates) {
            cout << c.name << " : " << c.votes << " votes\n";
        }
    }

    // ---------------- FILE HANDLING ----------------
    void saveUsers() {
        ofstream file("data/users.txt");
        for (auto &u : users) {
            file << u.username << " " << u.password << " " << u.hasVoted << endl;
        }
        file.close();
    }

    void loadUsers() {
        ifstream file("data/users.txt");
        if (!file) return;

        string u, p;
        bool v;

        while (file >> u >> p >> v) {
            users.push_back(User(u, p, v));
        }
        file.close();
    }

    void saveCandidates() {
        ofstream file("data/votes.txt");
        for (auto &c : candidates) {
            file << c.name << " " << c.votes << endl;
        }
        file.close();
    }

    void loadCandidates() {
        ifstream file("data/votes.txt");
        if (!file) return;

        string name;
        int votes;

        while (file >> name >> votes) {
            Candidate c(name);
            c.votes = votes;
            candidates.push_back(c);
        }
        file.close();
    }

    void saveResults() {
        ofstream file("data/results.txt");
        for (auto &c : candidates) {
            file << c.name << " : " << c.votes << endl;
        }
        file.close();
    }
};