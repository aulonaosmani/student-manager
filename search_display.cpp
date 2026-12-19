#include "search_display.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static bool readLine(const string& prompt, string& value) {
    cout << prompt;
    return static_cast<bool>(getline(cin >> ws, value));
}

static string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

static void printStudent(const Student& s) {
    cout << "ID: " << s.id
         << " | Emri: " << s.name
         << " | Mbiemri: " << s.surname
         << " | Nota: " << fixed << setprecision(2) << s.grade << "\n";
}

void searchStudent(const vector<Student>& students) {
    cout << "\n--- Kerko student ---\n";

    if (students.empty()) {
        cout << "Nuk ka studente ne liste.\n";
        return;
    }

    string choice;
   if (!readLine("Kerko sipas (1 = ID, 2 = Emri, 3 = Mbiemri): ", choice)) return;

    bool found = false;

    if (choice == "1") {
        string input;
        if (!readLine("Shkruani ID: ", input)) return;

        stringstream ss(input);
        int id;
        if (!(ss >> id) || !(ss >> ws).eof()) {
            cout << "ID e pavlefshme.\n";
            return;
        }

        for (size_t i = 0; i < students.size(); i++) {
            if (students[i].id == id) {
                printStudent(students[i]);
                found = true;
                break;
            }
        }
    } else if (choice == "2") {
        string name;
        if (!readLine("Shkruani emrin: ", name)) return;
        string target = toLower(name);

        for (size_t i = 0; i < students.size(); i++) {
            if (toLower(students[i].name) == target) {
                printStudent(students[i]);
                found = true;
            }
        }
    } else {
        cout
