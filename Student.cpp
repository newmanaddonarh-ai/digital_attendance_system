#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

struct Student {
    string id;
    string name;
};

vector<Student> students;

// ================= LOAD STUDENTS =================
void loadStudents() {
    ifstream file("students.csv");
    if (!file) return;

    string line;
    getline(file, line); // skip header

    while (getline(file, line)) {
        stringstream ss(line);
        Student s;

        getline(ss, s.id, ',');
        getline(ss, s.name);

        students.push_back(s);
    }

    file.close();
}

// ================= SAVE STUDENTS =================
void saveStudents() {
    ofstream file("students.csv");

    file << "ID,Name\n";

    for (auto s : students) {
        file << s.id << "," << s.name << endl;
    }

    file.close();
}

// ================= REGISTER STUDENT =================
void addStudent() {
    Student s;

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cin.ignore();
    cout << "Enter Student Name: ";
    getline(cin, s.name);

    students.push_back(s);
    saveStudents();

    cout << "Student registered successfully.\n";
}

// ================= SEARCH STUDENT =================
void searchStudent() {
    string id;
    cout << "\nEnter ID to search: ";
    cin >> id;

    for (auto s : students) {
        if (s.id == id) {
            cout << "Found: " << s.name << endl;
            return;
        }
    }

    cout << "Student not found.\n";
}

// ================= VIEW STUDENTS =================
void viewStudents() {
    cout << "\nRegistered Students:\n";

    for (auto s : students) {
        cout << s.id << " - " << s.name << endl;
    }
}

// ================= CREATE ATTENDANCE CSV =================
void createAttendanceFile() {
    ofstream file("attendance.csv");

    file << "ID,Name,Status\n";

    for (auto s : students) {
        file << s.id << "," << s.name << ",Absent\n";
    }

    file.close();

    cout << "Attendance CSV file created successfully.\n";
}

// ================= MARK ATTENDANCE =================
void markAttendance() {
    ifstream inFile("attendance.csv");

    if (!inFile) {
        cout << "Attendance file not found. Please create it first.\n";
        return;
    }

    vector<string> updatedLines;
    string line;

    // Read header
    getline(inFile, line);
    updatedLines.push_back(line);

    while (getline(inFile, line)) {

        stringstream ss(line);
        string id, name, status;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, status);

        cout << "Mark attendance for " << name << " (P = Present, A = Absent): ";
        char choice;
        cin >> choice;

        if (choice == 'P' || choice == 'p')
            status = "Present";
        else
            status = "Absent";

        string updatedRow = id + "," + name + "," + status;
        updatedLines.push_back(updatedRow);
    }

    inFile.close();

    // Rewrite updated data back to CSV
    ofstream outFile("attendance.csv");

    for (auto row : updatedLines) {
        outFile << row << endl;
    }

    outFile.close();

    cout << "Attendance has been recorded into attendance.csv successfully.\n";
}

// ================= MAIN =================
int main() {
    loadStudents();

    int choice;

    do {
        cout << "\n===== SIMPLE ATTENDANCE SYSTEM =====\n";
        cout << "1. Register Student\n";
        cout << "2. Search Student\n";
        cout << "3. View Students\n";
        cout << "4. Create Attendance CSV\n";
        cout << "5. Mark Attendance (Save to CSV)\n";
        cout << "0. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: searchStudent(); break;
            case 3: viewStudents(); break;
            case 4: createAttendanceFile(); break;
            case 5: markAttendance(); break;
            case 0: cout << "Program closed.\n"; break;
            default: cout << "Invalid option.\n";
        }

    } while (choice != 0);

    return 0;
}