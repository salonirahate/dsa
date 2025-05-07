#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    string roll;
    string name;
    string division;
    string address;
};

// Function to add student
void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "Enter Roll No: ";
    cin >> s.roll;
    cout << "Enter Name: ";
    cin >> s.name;
    cout << "Enter Division: ";
    cin >> s.division;
    cout << "Enter Address: ";
    cin >> s.address;

    file << s.roll << " " << s.name << " " << s.division << " " << s.address << endl;
    file.close();

    cout << "Student added successfully.\n";
}

// Function to display a particular student
void displayStudent() {
    string roll;
    cout << "Enter Roll No to search: ";
    cin >> roll;

    ifstream file("students.txt");
    Student s;
    bool found = false;

    while (file >> s.roll >> s.name >> s.division >> s.address) {
        if (s.roll == roll) {
            cout << "Student Found:\n";
            cout << "Roll No: " << s.roll << "\nName: " << s.name
                 << "\nDivision: " << s.division << "\nAddress: " << s.address << endl;
            found = true;
            break;
        }
    }
    file.close();

    if (!found)
        cout << "Student not found.\n";
}

// Function to delete a student
void deleteStudent() {
    string roll;
    cout << "Enter Roll No to delete: ";
    cin >> roll;

    ifstream inFile("students.txt");
    ofstream outFile("temp.txt");

    Student s;
    bool found = false;

    while (inFile >> s.roll >> s.name >> s.division >> s.address) {
        if (s.roll != roll) {
            outFile << s.roll << " " << s.name << " " << s.division << " " << s.address << endl;
        } else {
            found = true;
        }
    }

    inFile.close();
    outFile.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student deleted successfully.\n";
    else
        cout << "Student not found.\n";
}

int main() {
    int choice;
    do {
        cout << "\n--- Student Information System ---\n";
        cout << "1. Add Student\n2. Display Student\n3. Delete Student\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudent(); break;
        case 3: deleteStudent(); break;
        case 4: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}
