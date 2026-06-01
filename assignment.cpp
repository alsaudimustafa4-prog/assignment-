#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

class Student {
public:
    string rollNumber;
    string name;
    int age;
};

void displayStudents() {
    ifstream file("student.txt");

    if (!file) {
        cout << "File not found!" << endl;
        return;
    }

    string line;
    cout << "\n--- Student Records ---\n";

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string ageStr;

        getline(ss, s.rollNumber, ',');
        getline(ss, s.name, ',');
        getline(ss, ageStr, ',');

        s.age = stoi(ageStr);

        cout << "Roll Number: " << s.rollNumber
             << "\nName: " << s.name
             << "\nAge: " << s.age
             << "\n----------------------\n";
    }

    file.close();
}
void searchStudent() {
    string roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    ifstream file("student.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string ageStr;

        getline(ss, s.rollNumber, ',');
        getline(ss, s.name, ',');
        getline(ss, ageStr, ',');

        if (s.rollNumber == roll) {
            cout << "\nStudent Found\n";
            cout << "Roll Number: " << s.rollNumber << endl;
            cout << "Name: " << s.name << endl;
            cout << "Age: " << ageStr << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found!" << endl;
    }

    file.close();
}

void updateStudent() {
    string roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    ifstream file("student.txt");
    vector<Student> students;
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string ageStr;

        getline(ss, s.rollNumber, ',');
        getline(ss, s.name, ',');
        getline(ss, ageStr, ',');
        s.age = stoi(ageStr);

        if (s.rollNumber == roll) {
            found = true;

            cout << "Enter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;
        }

        students.push_back(s);
    }

    file.close();

    if (!found) {
        cout << "Student not found!" << endl;
        return;
    }

    ofstream outFile("student.txt");

    for (Student s : students) {
        outFile << s.rollNumber << ","
                << s.name << ","
                << s.age << endl;
    }

    outFile.close();
    cout << "Record updated successfully!" << endl;
}

void deleteStudent() {
    string roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    ifstream file("student.txt");
    vector<Student> students;
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string ageStr;

        getline(ss, s.rollNumber, ',');
        getline(ss, s.name, ',');
        getline(ss, ageStr, ',');
        s.age = stoi(ageStr);

        if (s.rollNumber == roll) {
            found = true;
            continue;
        }

        students.push_back(s);
    }

    file.close();

    if (!found) {
        cout << "Student not found!" << endl;
        return;
    }

    ofstream outFile("student.txt");

    for (Student s : students) {
        outFile << s.rollNumber << ","
                << s.name << ","
                << s.age << endl;
    }

    outFile.close();
    cout << "Record deleted successfully!" << endl;
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Display All Students\n";
        cout << "2. Search Student\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            displayStudents();
            break;

        case 2:
            searchStudent();
            break;

        case 3:
            updateStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);

    return 0;
}