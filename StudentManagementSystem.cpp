#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;

    void input() {
        cout << "Enter Student ID: ";
        cin >> id;

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();
        cout << "Enter Course: ";
        getline(cin, course);
    }

    void display() {
        cout << left << setw(10) << id
             << setw(25) << name
             << setw(10) << age
             << setw(20) << course << endl;
    }
};

const string FILE_NAME = "students.txt";

void addStudent() {
    Student s;
    s.input();

    ofstream file(FILE_NAME, ios::app);

    file << s.id << "|"
         << s.name << "|"
         << s.age << "|"
         << s.course << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents() {
    ifstream file(FILE_NAME);

    Student s;
    string temp;

    cout << "\n-------------------------------------------------------------\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Course" << endl;
    cout << "-------------------------------------------------------------\n";

    while (getline(file, temp, '|')) {
        s.id = stoi(temp);

        getline(file, s.name, '|');

        getline(file, temp, '|');
        s.age = stoi(temp);

        getline(file, s.course);

        s.display();
    }

    file.close();
}

void searchStudent() {
    int searchId;
    cout << "Enter Student ID to Search: ";
    cin >> searchId;

    ifstream file(FILE_NAME);

    Student s;
    string temp;
    bool found = false;

    while (getline(file, temp, '|')) {
        s.id = stoi(temp);

        getline(file, s.name, '|');

        getline(file, temp, '|');
        s.age = stoi(temp);

        getline(file, s.course);

        if (s.id == searchId) {
            cout << "\nStudent Found:\n";
            s.display();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Student Not Found!\n";
}

void updateStudent() {
    int updateId;
    cout << "Enter Student ID to Update: ";
    cin >> updateId;

    ifstream file(FILE_NAME);
    vector<Student> students;

    Student s;
    string temp;
    bool found = false;

    while (getline(file, temp, '|')) {
        s.id = stoi(temp);

        getline(file, s.name, '|');

        getline(file, temp, '|');
        s.age = stoi(temp);

        getline(file, s.course);

        if (s.id == updateId) {
            cout << "\nEnter New Details:\n";
            s.input();
            found = true;
        }

        students.push_back(s);
    }

    file.close();

    ofstream outFile(FILE_NAME);

    for (auto st : students) {
        outFile << st.id << "|"
                << st.name << "|"
                << st.age << "|"
                << st.course << endl;
    }

    outFile.close();

    if (found)
        cout << "Record Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

void deleteStudent() {
    int deleteId;
    cout << "Enter Student ID to Delete: ";
    cin >> deleteId;

    ifstream file(FILE_NAME);
    vector<Student> students;

    Student s;
    string temp;
    bool found = false;

    while (getline(file, temp, '|')) {
        s.id = stoi(temp);

        getline(file, s.name, '|');

        getline(file, temp, '|');
        s.age = stoi(temp);

        getline(file, s.course);

        if (s.id == deleteId) {
            found = true;
            continue;
        }

        students.push_back(s);
    }

    file.close();

    ofstream outFile(FILE_NAME);

    for (auto st : students) {
        outFile << st.id << "|"
                << st.name << "|"
                << st.age << "|"
                << st.course << endl;
    }

    outFile.close();

    if (found)
        cout << "Record Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

int main() {
    int choice;
    do {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchStudent(); break;
        case 4: updateStudent(); break;
        case 5: deleteStudent(); break;
        case 6: cout << "Exiting Program...\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
