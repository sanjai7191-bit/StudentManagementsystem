#include "Student.h"
#include <sstream>
#include <iomanip>
#include <regex>

// ─── Constructors ─────────────────────────────────────────────────────────────

Student::Student()
    : id(0), name(""), age(0), course(""), cgpa(0.0f), email(""), phone("") {}

Student::Student(int id, const std::string& name, int age, const std::string& course,
                 float cgpa, const std::string& email, const std::string& phone)
    : id(id), name(name), age(age), course(course),
      cgpa(cgpa), email(email), phone(phone) {}

// ─── Getters ──────────────────────────────────────────────────────────────────

int         Student::getId()     const { return id; }
std::string Student::getName()   const { return name; }
int         Student::getAge()    const { return age; }
std::string Student::getCourse() const { return course; }
float       Student::getCgpa()   const { return cgpa; }
std::string Student::getEmail()  const { return email; }
std::string Student::getPhone()  const { return phone; }

// ─── Setters ──────────────────────────────────────────────────────────────────

void Student::setId(int id)                       { this->id = id; }
void Student::setName(const std::string& name)    { this->name = name; }
void Student::setAge(int age)                     { this->age = age; }
void Student::setCourse(const std::string& c)     { this->course = c; }
void Student::setCgpa(float cgpa)                 { this->cgpa = cgpa; }
void Student::setEmail(const std::string& email)  { this->email = email; }
void Student::setPhone(const std::string& phone)  { this->phone = phone; }

// ─── Display ──────────────────────────────────────────────────────────────────

void Student::display() const {
    std::cout << "\n";
    std::cout << "  ┌─────────────────────────────────────────┐\n";
    std::cout << "  │          STUDENT RECORD DETAILS          │\n";
    std::cout << "  ├─────────────────────────────────────────┤\n";
    std::cout << "  │  ID     : " << std::left << std::setw(30) << id       << "│\n";
    std::cout << "  │  Name   : " << std::left << std::setw(30) << name     << "│\n";
    std::cout << "  │  Age    : " << std::left << std::setw(30) << age      << "│\n";
    std::cout << "  │  Course : " << std::left << std::setw(30) << course   << "│\n";
    std::cout << "  │  CGPA   : " << std::left << std::setw(30)
              << std::fixed << std::setprecision(2) << cgpa                 << "│\n";
    std::cout << "  │  Email  : " << std::left << std::setw(30) << email    << "│\n";
    std::cout << "  │  Phone  : " << std::left << std::setw(30) << phone    << "│\n";
    std::cout << "  └─────────────────────────────────────────┘\n";
}

void Student::displayTableRow() const {
    std::cout << "│ " << std::left
              << std::setw(5)  << id      << " │ "
              << std::setw(18) << name.substr(0, 18) << " │ "
              << std::setw(3)  << age     << " │ "
              << std::setw(18) << course.substr(0, 18) << " │ "
              << std::setw(4)  << std::fixed << std::setprecision(2) << cgpa << " │\n";
}

// ─── Serialization ────────────────────────────────────────────────────────────

std::string Student::serialize() const {
    // Format: id|name|age|course|cgpa|email|phone
    std::ostringstream oss;
    oss << id << "|"
        << name << "|"
        << age << "|"
        << course << "|"
        << std::fixed << std::setprecision(2) << cgpa << "|"
        << email << "|"
        << phone;
    return oss.str();
}

Student Student::deserialize(const std::string& data) {
    Student s;
    std::istringstream iss(data);
    std::string token;
    int field = 0;

    while (std::getline(iss, token, '|')) {
        switch (field++) {
            case 0: s.id     = std::stoi(token);          break;
            case 1: s.name   = token;                      break;
            case 2: s.age    = std::stoi(token);           break;
            case 3: s.course = token;                      break;
            case 4: s.cgpa   = std::stof(token);           break;
            case 5: s.email  = token;                      break;
            case 6: s.phone  = token;                      break;
        }
    }
    return s;
}

// ─── Validation ───────────────────────────────────────────────────────────────

bool Student::isValidEmail(const std::string& email) {
    // Basic email validation: must contain @ and a dot after it
    size_t atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0) return false;
    size_t dotPos = email.find('.', atPos);
    if (dotPos == std::string::npos || dotPos == email.length() - 1) return false;
    return true;
}

bool Student::isValidPhone(const std::string& phone) {
    if (phone.length() < 7 || phone.length() > 15) return false;
    for (char c : phone) {
        if (!std::isdigit(c) && c != '+' && c != '-' && c != ' ') return false;
    }
    return true;
}

bool Student::isValidCGPA(float cgpa) {
    return cgpa >= 0.0f && cgpa <= 10.0f;
}
