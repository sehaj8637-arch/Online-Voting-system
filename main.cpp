#include <iostream>
#include "system.cpp"

using namespace std;

int main() {
    VotingSystem vs;
    int choice;

    do {
        cout << "\n===== ONLINE VOTING SYSTEM =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            vs.registerUser();
        }
        else if (choice == 2) {
            int userIndex = vs.loginUser();
            if (userIndex == -1) {
                cout << "Invalid login!\n";
            } else {
                vs.vote(userIndex);
            }
        }
        else if (choice == 3) {
            string pass;
            cout << "Enter admin password: ";
            cin >> pass;

            if (pass == "admin123") {
                vs.adminPanel();
            } else {
                cout << "Wrong password!\n";
            }
        }

    } while (choice != 4);

    return 0;
}