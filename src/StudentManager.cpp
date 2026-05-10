#include "StudentManager.h"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <numeric>
#include <stdexcept>

StudentManager::StudentManager(const std::string& filename)
    : fileHandler(filename) {
    load();
}

// ─── ID Generation ────────────────────────────────────────────────────────────

int StudentManager::generateId() {
    if (students.empty()) return 1001;
    int maxId = 0;
    for (const auto& s : students) {
        if (s.getId() > maxId) maxId = s.getId();
    }
    return maxId + 1;
}

int StudentManager::findIndexById(int id) const {
    for (int i = 0; i < (int)students.size(); ++i) {
        if (students[i].getId() == id) return i;
    }
    return -1;
}

// ─── Add Student ──────────────────────────────────────────────────────────────

bool StudentManager::addStudent(const std::string& name, int age,
                                const std::string& course, float cgpa,
                                const std::string& email, const std::string& phone) {
    // Validate inputs
    if (name.empty() || course.empty()) return false;
    if (!Student::isValidEmail(email)) return false;
    if (!Student::isValidPhone(phone)) return false;
    if (!Student::isValidCGPA(cgpa)) return false;
    if (age < 15 || age > 80) return false;

    int newId = generateId();
    Student s(newId, name, age, course, cgpa, email, phone);
    students.push_back(s);
    return save();
}

// ─── Update Student ───────────────────────────────────────────────────────────

bool StudentManager::updateStudent(int id, const std::string& name, int age,
                                   const std::string& course, float cgpa,
                                   const std::string& email, const std::string& phone) {
    int idx = findIndexById(id);
    if (idx == -1) return false;

    if (!Student::isValidEmail(email)) return false;
    if (!Student::isValidPhone(phone)) return false;
    if (!Student::isValidCGPA(cgpa)) return false;
    if (age < 15 || age > 80) return false;

    students[idx].setName(name);
    students[idx].setAge(age);
    students[idx].setCourse(course);
    students[idx].setCgpa(cgpa);
    students[idx].setEmail(email);
    students[idx].setPhone(phone);

    return save();
}

// ─── Delete Student ───────────────────────────────────────────────────────────

bool StudentManager::deleteStudent(int id) {
    int idx = findIndexById(id);
    if (idx == -1) return false;

    students.erase(students.begin() + idx);
    return save();
}

// ─── Display All Students ─────────────────────────────────────────────────────

void StudentManager::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "\n  [INFO] No student records found.\n";
        return;
    }

    std::cout << "\n";
    std::cout << "┌───────────────────────────────────────────────────────────┐\n";
    std::cout << "│                   ALL STUDENT RECORDS                     │\n";
    std::cout << "├───────┬────────────────────┬─────┬────────────────────┬──────┤\n";
    std::cout << "│ ID    │ Name               │ Age │ Course             │ CGPA │\n";
    std::cout << "├───────┼────────────────────┼─────┼────────────────────┼──────┤\n";

    for (const auto& s : students) {
        s.displayTableRow();
    }

    std::cout << "└───────┴────────────────────┴─────┴────────────────────┴──────┘\n";
    std::cout << "  Total Records: " << students.size() << "\n\n";
}

// ─── Display Single Student ───────────────────────────────────────────────────

void StudentManager::displayStudent(int id) const {
    int idx = findIndexById(id);
    if (idx == -1) {
        std::cout << "\n  [ERROR] Student with ID " << id << " not found.\n";
        return;
    }
    students[idx].display();
}

// ─── Search ───────────────────────────────────────────────────────────────────

std::vector<Student> StudentManager::searchByName(const std::string& name) const {
    std::vector<Student> results;
    std::string lowerName = name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    for (const auto& s : students) {
        std::string sName = s.getName();
        std::transform(sName.begin(), sName.end(), sName.begin(), ::tolower);
        if (sName.find(lowerName) != std::string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

std::vector<Student> StudentManager::searchByCourse(const std::string& course) const {
    std::vector<Student> results;
    std::string lowerCourse = course;
    std::transform(lowerCourse.begin(), lowerCourse.end(), lowerCourse.begin(), ::tolower);

    for (const auto& s : students) {
        std::string sCourse = s.getCourse();
        std::transform(sCourse.begin(), sCourse.end(), sCourse.begin(), ::tolower);
        if (sCourse.find(lowerCourse) != std::string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

// ─── Sort ─────────────────────────────────────────────────────────────────────

void StudentManager::sortById() {
    std::sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) { return a.getId() < b.getId(); });
}

void StudentManager::sortByName() {
    std::sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) { return a.getName() < b.getName(); });
}

void StudentManager::sortByCGPA() {
    std::sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) { return a.getCgpa() > b.getCgpa(); });
}

// ─── Statistics ───────────────────────────────────────────────────────────────

void StudentManager::displayStatistics() const {
    if (students.empty()) {
        std::cout << "\n  [INFO] No data available for statistics.\n";
        return;
    }

    float total = 0.0f, maxCgpa = -1.0f, minCgpa = 11.0f;
    std::string topStudent, bottomStudent;
    int totalAge = 0;

    for (const auto& s : students) {
        total += s.getCgpa();
        totalAge += s.getAge();
        if (s.getCgpa() > maxCgpa) { maxCgpa = s.getCgpa(); topStudent = s.getName(); }
        if (s.getCgpa() < minCgpa) { minCgpa = s.getCgpa(); bottomStudent = s.getName(); }
    }

    float avgCgpa = total / students.size();
    float avgAge  = (float)totalAge / students.size();

    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║           SYSTEM STATISTICS              ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  Total Students  : " << std::left << std::setw(22) << students.size() << "║\n";
    std::cout << "  ║  Average CGPA    : " << std::left << std::setw(22)
              << std::fixed << std::setprecision(2) << avgCgpa << "║\n";
    std::cout << "  ║  Highest CGPA    : " << std::left << std::setw(22)
              << std::fixed << std::setprecision(2) << maxCgpa << "║\n";
    std::cout << "  ║  Top Student     : " << std::left << std::setw(22) << topStudent << "║\n";
    std::cout << "  ║  Lowest CGPA     : " << std::left << std::setw(22)
              << std::fixed << std::setprecision(2) << minCgpa << "║\n";
    std::cout << "  ║  Average Age     : " << std::left << std::setw(22)
              << std::fixed << std::setprecision(1) << avgAge << "║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n\n";
}

// ─── Persistence ──────────────────────────────────────────────────────────────

bool StudentManager::save() {
    return fileHandler.saveStudents(students);
}

bool StudentManager::load() {
    students = fileHandler.loadStudents();
    return true;
}

int StudentManager::getStudentCount() const {
    return (int)students.size();
}
