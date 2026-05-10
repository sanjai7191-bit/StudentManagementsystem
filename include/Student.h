#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

class Student {
private:
    int id;
    std::string name;
    int age;
    std::string course;
    float cgpa;
    std::string email;
    std::string phone;

public:
    // Constructors
    Student();
    Student(int id, const std::string& name, int age, const std::string& course,
            float cgpa, const std::string& email, const std::string& phone);

    // Getters
    int getId() const;
    std::string getName() const;
    int getAge() const;
    std::string getCourse() const;
    float getCgpa() const;
    std::string getEmail() const;
    std::string getPhone() const;

    // Setters
    void setId(int id);
    void setName(const std::string& name);
    void setAge(int age);
    void setCourse(const std::string& course);
    void setCgpa(float cgpa);
    void setEmail(const std::string& email);
    void setPhone(const std::string& phone);

    // Display
    void display() const;
    void displayTableRow() const;

    // Serialization
    std::string serialize() const;
    static Student deserialize(const std::string& data);

    // Validation
    static bool isValidEmail(const std::string& email);
    static bool isValidPhone(const std::string& phone);
    static bool isValidCGPA(float cgpa);
};

#endif // STUDENT_H
