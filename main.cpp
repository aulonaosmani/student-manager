#include <iostream>
#include <vector>
#include <string>
#include <limits>

#include "student.h"
#include "add_delete.h"
#include "search_display.h"
#include "file_storage.h"

using namespace std;

void showMenu() {
    cout << "\n===== MENAXHIMI I STUDENTEVE =====\n";
    cout << "1. Shto student\n";
    cout << "2. Fshi student\n";
    cout << "3. Kerko student\n";
    cout << "4. Shfaq te gjithe studentet\n";
    cout << "5. Ruaj ne file\n";
    cout << "0. Dil\n";
    cout << "Zgjedhja juaj: ";
}

int main() {
    vector<Student> students;
    const string filename = "students.txt";

    loadFromFile(students, filename);

    int choice;
    do {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ju lutem shkruani nje numer.\n";
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                addStudent(students);
                break;
            case 2:
                deleteStudent(students);
                break;
            case 3:
                searchStudent(students);
                break;
            case 4:
                displayAll(students);
                break;
            case 5:
                saveToFile(students, filename);
                cout << "Te dhenat u ruajten.\n";
                break;
            case 0:
                saveToFile(students, filename);
                cout << "Programi u mbyll. Mirupafshim!\n";
                break;
            default:
                cout << "Zgjedhje e pavlefshme. Provoni perseri.\n";
        }
    } while (choice != 0);

    return 0;
}