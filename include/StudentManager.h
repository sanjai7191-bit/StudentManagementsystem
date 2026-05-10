#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include <vector>
#include <string>
#include "Student.h"
#include "FileHandler.h"

class StudentManager {
private:
    std::vector<Student> students;
    FileHandler fileHandler;

    int generateId();
    int findIndexById(int id) const;

public:
    explicit StudentManager(const std::string& filename);

    // CRUD Operations
    bool addStudent(const std::string& name, int age, const std::string& course,
                    float cgpa, const std::string& email, const std::string& phone);
    bool updateStudent(int id, const std::string& name, int age, const std::string& course,
                       float cgpa, const std::string& email, const std::string& phone);
    bool deleteStudent(int id);

    // Display
    void displayAllStudents() const;
    void displayStudent(int id) const;

    // Search
    std::vector<Student> searchByName(const std::string& name) const;
    std::vector<Student> searchByCourse(const std::string& course) const;

    // Sort
    void sortById();
    void sortByName();
    void sortByCGPA();

    // Statistics
    void displayStatistics() const;

    // Persistence
    bool save();
    bool load();

    int getStudentCount() const;
};

#endif // STUDENTMANAGER_H
