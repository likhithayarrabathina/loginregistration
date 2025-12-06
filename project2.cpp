#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Function to check if a username already exists
bool isUsernameTaken(const string& username) {
    ifstream file("users.txt");
    if (!file) return false; // File doesn't exist yet
    string storedUsername, storedPassword;
    while (file >> storedUsername >> storedPassword) {
        if (storedUsername == username) return true;
    }
    return false;
}

// Function to register a new user
void registerUser() {
    string username, password;
    cout << "\nEnter a username: ";
    cin >> username;

    if (username.empty()) {
        cout << "Error: Username cannot be empty.\n";
        return;
    }

    if (isUsernameTaken(username)) {
        cout << "Error: Username already exists.\n";
        return;
    }

    cout << "Enter a password: ";
    cin >> password;

    if (password.empty()) {
        cout << "Error: Password cannot be empty.\n";
        return;
    }

    // Append credentials to the file
    ofstream file("users.txt", ios::app);
    if (!file) {
        cout << "Error: Could not open file to store credentials.\n";
        return;
    }
    file << username << " " << password << endl;
    file.close();

    cout << "Registration successful!\n";
}

// Function to login a user
void loginUser() {
    string username, password;
    cout << "\nEnter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");
    if (!file) {
        cout << "Error: No users registered yet.\n";
        return;
    }

    string storedUsername, storedPassword;
    bool success = false;

    while (file >> storedUsername >> storedPassword) {
        if (storedUsername == username && storedPassword == password) {
            success = true;
            break;
        }
    }

    if (success)
        cout << "Login successful! Welcome, " << username << "!\n";
    else
        cout << "Error: Invalid username or password.\n";
}

int main() {
    int choice;
    do {
        cout << "\n--- Login and Registration System ---\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;
}
