// Student Management System
// A C++ console application to add, view, search, update and delete
// student records, saved to a text file using file handling.

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

struct Student {
    int rollNumber;
    std::string name;
    int age;
    std::string course;
    double marks;
};

const std::string DATA_FILE = "students.txt";

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInput();
            return value;
        }
        std::cout << "Please enter a valid number.\n";
        clearInput();
    }
}

double readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInput();
            return value;
        }
        std::cout << "Please enter a valid number.\n";
        clearInput();
    }
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// File format: rollNumber|name|age|course|marks (one student per line)
void saveStudents(const std::vector<Student>& students) {
    std::ofstream file(DATA_FILE);
    if (!file) {
        std::cout << "Warning: could not open " << DATA_FILE << " for writing.\n";
        return;
    }
    for (const Student& s : students) {
        file << s.rollNumber << '|' << s.name << '|' << s.age << '|'
             << s.course << '|' << s.marks << '\n';
    }
}

std::vector<Student> loadStudents() {
    std::vector<Student> students;
    std::ifstream file(DATA_FILE);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        Student s;
        std::size_t p1 = line.find('|');
        std::size_t p2 = line.find('|', p1 + 1);
        std::size_t p3 = line.find('|', p2 + 1);
        std::size_t p4 = line.find('|', p3 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos ||
            p3 == std::string::npos || p4 == std::string::npos) continue;
        s.rollNumber = std::stoi(line.substr(0, p1));
        s.name = line.substr(p1 + 1, p2 - p1 - 1);
        s.age = std::stoi(line.substr(p2 + 1, p3 - p2 - 1));
        s.course = line.substr(p3 + 1, p4 - p3 - 1);
        s.marks = std::stod(line.substr(p4 + 1));
        students.push_back(s);
    }
    return students;
}

void printStudent(const Student& s) {
    std::cout << std::left << std::setw(10) << s.rollNumber
              << std::setw(25) << s.name
              << std::setw(8) << s.age
              << std::setw(20) << s.course
              << s.marks << '\n';
}

void addStudent(std::vector<Student>& students) {
    Student s;
    s.rollNumber = readInt("Enter roll number: ");
    for (const Student& existing : students) {
        if (existing.rollNumber == s.rollNumber) {
            std::cout << "A student with this roll number already exists.\n";
            return;
        }
    }
    s.name = readLine("Enter name: ");
    s.age = readInt("Enter age: ");
    s.course = readLine("Enter course: ");
    s.marks = readDouble("Enter marks: ");
    students.push_back(s);
    saveStudents(students);
    std::cout << "Student added successfully.\n";
}

void viewStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No student records found.\n";
        return;
    }
    std::cout << std::left << std::setw(10) << "Roll"
              << std::setw(25) << "Name"
              << std::setw(8) << "Age"
              << std::setw(20) << "Course" << "Marks\n";
    std::cout << std::string(70, '-') << '\n';
    for (const Student& s : students) printStudent(s);
}

void searchStudent(const std::vector<Student>& students) {
    int roll = readInt("Enter roll number to search: ");
    for (const Student& s : students) {
        if (s.rollNumber == roll) {
            std::cout << "Student found:\n";
            printStudent(s);
            return;
        }
    }
    std::cout << "No student found with roll number " << roll << ".\n";
}

void updateStudent(std::vector<Student>& students) {
    int roll = readInt("Enter roll number to update: ");
    for (Student& s : students) {
        if (s.rollNumber == roll) {
            s.name = readLine("Enter new name: ");
            s.age = readInt("Enter new age: ");
            s.course = readLine("Enter new course: ");
            s.marks = readDouble("Enter new marks: ");
            saveStudents(students);
            std::cout << "Student updated successfully.\n";
            return;
        }
    }
    std::cout << "No student found with roll number " << roll << ".\n";
}

void deleteStudent(std::vector<Student>& students) {
    int roll = readInt("Enter roll number to delete: ");
    auto it = std::remove_if(students.begin(), students.end(),
        [roll](const Student& s) { return s.rollNumber == roll; });
    if (it == students.end()) {
        std::cout << "No student found with roll number " << roll << ".\n";
        return;
    }
    students.erase(it, students.end());
    saveStudents(students);
    std::cout << "Student deleted successfully.\n";
}

int main() {
    std::vector<Student> students = loadStudents();
    int choice = 0;
    while (choice != 6) {
        std::cout << "\n===== Student Management System =====\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. View All Students\n";
        std::cout << "3. Search Student\n";
        std::cout << "4. Update Student\n";
        std::cout << "5. Delete Student\n";
        std::cout << "6. Exit\n";
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addStudent(students); break;
            case 2: viewStudents(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6: std::cout << "Goodbye!\n"; break;
            default: std::cout << "Invalid choice. Please try again.\n";
        }
    }
    return 0;
}
