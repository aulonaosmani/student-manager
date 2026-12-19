#include "add_delete.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Lexon nje numer te plote. Kthen false vetem nese mbyllet hyrja (EOF).
static bool readInt(const string& prompt, int& value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin >> ws, line)) {
            return false;
        }
        stringstream ss(line);
        if (ss >> value && (ss >> ws).eof()) {
            return true;
        }
        cout << "Vlere e pavlefshme. Shkruani nje numer te plote.\n";
    }
}

// Lexon nje numer dhjetor (p.sh. 8.5).
static bool readDouble(const string& prompt, double& value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin >> ws, line)) {
            return false;
        }
        stringstream ss(line);
        if (ss >> value && (ss >> ws).eof()) {
            return true;
        }
        cout << "Vlere e pavlefshme. Shkruani nje numer (p.sh. 8.5).\n";
    }
}

// Lexon nje tekst; lejon edhe emra me hapesire (p.sh. Ana Maria).
static bool readText(const string& prompt, string& value) {
    cout << prompt;
    return static_cast<bool>(getline(cin >> ws, value));
}

// Kthen poziten e studentit me kete id, ose -1 nese nuk ekziston.
static int findIndexById(const vector<Student>& students, int id) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}