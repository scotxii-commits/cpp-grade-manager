// Student Grade Manager
// Self-made portfolio sample: a small, clean C++ console application.
//
// Features:
//   - Add, list, search, update, and delete student records
//   - Input validation (unique positive ID, non-empty name, grade 0-100)
//   - Letter grade calculation (A/B/C/D/F)
//   - Class average summary
//
// Build: g++ -std=c++17 -Wall -Wextra -O2 -o grade_manager main.cpp
// Run:   ./grade_manager

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>

namespace {

struct Student {
    int id;
    std::string name;
    double grade;  // 0-100
};

char letterGrade(double grade) {
    if (grade >= 90.0) return 'A';
    if (grade >= 80.0) return 'B';
    if (grade >= 70.0) return 'C';
    if (grade >= 60.0) return 'D';
    return 'F';
}

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Reads a whole line. Returns false on EOF so the program can exit cleanly.
bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) return false;
    out = trim(out);
    return true;
}

// Reads an integer, re-prompting on invalid input. Returns false on EOF.
bool readInt(const std::string& prompt, int& out) {
    std::string line;
    while (true) {
        if (!readLine(prompt, line)) return false;
        try {
            std::size_t used = 0;
            const int value = std::stoi(line, &used);
            if (used == line.size()) {
                out = value;
                return true;
            }
        } catch (const std::exception&) {
            // fall through to the error message
        }
        std::cout << "Invalid number, please try again.\n";
    }
}

// Reads a grade in [0, 100], re-prompting on invalid input. False on EOF.
bool readGrade(const std::string& prompt, double& out) {
    std::string line;
    while (true) {
        if (!readLine(prompt, line)) return false;
        try {
            std::size_t used = 0;
            const double value = std::stod(line, &used);
            if (used == line.size() && value >= 0.0 && value <= 100.0) {
                out = value;
                return true;
            }
        } catch (const std::exception&) {
            // fall through to the error message
        }
        std::cout << "Grade must be a number between 0 and 100.\n";
    }
}

int findIndex(const std::vector<Student>& students, int id) {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void printStudent(const Student& student) {
    std::cout << "ID: " << student.id
              << " | Name: " << student.name
              << " | Grade: " << std::fixed << std::setprecision(1)
              << student.grade
              << " (" << letterGrade(student.grade) << ")\n";
    std::cout.unsetf(std::ios::floatfield);
}

bool addStudent(std::vector<Student>& students) {
    int id = 0;
    if (!readInt("Student ID: ", id)) return false;
    if (id <= 0) {
        std::cout << "ID must be a positive number.\n";
        return true;
    }
    if (findIndex(students, id) != -1) {
        std::cout << "A student with ID " << id << " already exists.\n";
        return true;
    }

    std::string name;
    if (!readLine("Student name: ", name)) return false;
    if (name.empty()) {
        std::cout << "Name cannot be empty.\n";
        return true;
    }

    double grade = 0.0;
    if (!readGrade("Grade (0-100): ", grade)) return false;

    students.push_back({id, name, grade});
    std::cout << "Student added.\n";
    return true;
}

void listStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students recorded yet.\n";
        return;
    }
    std::vector<Student> sorted = students;
    std::sort(sorted.begin(), sorted.end(),
              [](const Student& a, const Student& b) { return a.id < b.id; });
    for (const Student& student : sorted) printStudent(student);
}

bool searchStudent(const std::vector<Student>& students) {
    int id = 0;
    if (!readInt("Student ID to search: ", id)) return false;
    const int index = findIndex(students, id);
    if (index == -1) {
        std::cout << "No student found with ID " << id << ".\n";
    } else {
        printStudent(students[static_cast<std::size_t>(index)]);
    }
    return true;
}

bool updateGrade(std::vector<Student>& students) {
    int id = 0;
    if (!readInt("Student ID to update: ", id)) return false;
    const int index = findIndex(students, id);
    if (index == -1) {
        std::cout << "No student found with ID " << id << ".\n";
        return true;
    }
    double grade = 0.0;
    if (!readGrade("New grade (0-100): ", grade)) return false;
    students[static_cast<std::size_t>(index)].grade = grade;
    std::cout << "Grade updated.\n";
    return true;
}

bool deleteStudent(std::vector<Student>& students) {
    int id = 0;
    if (!readInt("Student ID to delete: ", id)) return false;
    const int index = findIndex(students, id);
    if (index == -1) {
        std::cout << "No student found with ID " << id << ".\n";
        return true;
    }
    students.erase(students.begin() + index);
    std::cout << "Student deleted.\n";
    return true;
}

void classAverage(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students recorded yet.\n";
        return;
    }
    const double total = std::accumulate(
        students.begin(), students.end(), 0.0,
        [](double sum, const Student& s) { return sum + s.grade; });
    const double average = total / static_cast<double>(students.size());
    std::cout << "Students: " << students.size()
              << " | Class average: " << std::fixed << std::setprecision(2)
              << average << " (" << letterGrade(average) << ")\n";
    std::cout.unsetf(std::ios::floatfield);
}

void printMenu() {
    std::cout << "\n=== Student Grade Manager ===\n"
              << "1. Add student\n"
              << "2. List students\n"
              << "3. Search by ID\n"
              << "4. Update grade\n"
              << "5. Delete student\n"
              << "6. Class average\n"
              << "0. Exit\n";
}

}  // namespace

int main() {
    std::vector<Student> students;
    bool running = true;

    while (running) {
        printMenu();
        int choice = -1;
        if (!readInt("Choose an option: ", choice)) break;

        switch (choice) {
            case 1: running = addStudent(students); break;
            case 2: listStudents(students); break;
            case 3: running = searchStudent(students); break;
            case 4: running = updateGrade(students); break;
            case 5: running = deleteStudent(students); break;
            case 6: classAverage(students); break;
            case 0: running = false; break;
            default: std::cout << "Unknown option, please choose 0-6.\n"; break;
        }
    }

    std::cout << "Goodbye.\n";
    return 0;
}
