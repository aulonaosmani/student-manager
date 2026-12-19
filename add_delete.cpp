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

void addStudent(vector<Student>& students) {
    const double MIN_GRADE = 5.0;
    const double MAX_GRADE = 10.0;

    Student s;

    cout << "\n--- Shto student ---\n";

    while (true) {
        if (!readInt("ID: ", s.id)) return;

        if (s.id <= 0) {
            cout << "ID duhet te jete numer pozitiv.\n";
        } else if (findIndexById(students, s.id) != -1) {
            cout << "Ekziston nje student me kete ID. Provoni nje tjeter.\n";
        } else {
            break;
        }
    }

    if (!readText("Emri: ", s.name)) return;
    if (!readText("Mbiemri: ", s.surname)) return;

    while (true) {
        if (!readDouble("Nota (5-10): ", s.grade)) return;

        if (s.grade >= MIN_GRADE && s.grade <= MAX_GRADE) {
            break;
        }
        cout << "Nota duhet te jete nga 5 deri ne 10.\n";
    }

    students.push_back(s);
    cout << "Studenti u shtua me sukses.\n";
}

void deleteStudent(vector<Student>& students) {
    cout << "\n--- Fshi student ---\n";

    if (students.empty()) {
        cout << "Nuk ka studente ne liste.\n";
        return;
    }

    int id;
    if (!readInt("ID e studentit qe doni ta fshini: ", id)) return;

    int index = findIndexById(students, id);
    if (index == -1) {
        cout << "Studenti me ID " << id << " nuk u gjet.\n";
        return;
    }

    cout << "Studenti " << students[index].name << " "
         << students[index].surname << " u fshi me sukses.\n";
    students.erase(students.begin() + index);
}