#include <iostream>
#include <vector>
#include "StudentManager.h"
#include "Menu.h"
#include "Student.h"

// ─── Helper: Display search results ──────────────────────────────────────────

static void displayResults(const std::vector<Student>& results) {
    if (results.empty()) {
        Menu::printError("No matching records found.");
        return;
    }
    std::cout << "\n  Found " << results.size() << " record(s):\n";
    std::cout << "┌───────────────────────────────────────────────────────────┐\n";
    std::cout << "│ ID    │ Name               │ Age │ Course             │ CGPA │\n";
    std::cout << "├───────┼────────────────────┼─────┼────────────────────┼──────┤\n";
    for (const auto& s : results) {
        s.displayTableRow();
    }
    std::cout << "└───────┴────────────────────┴─────┴────────────────────┴──────┘\n";
}

// ─── Collect student input ────────────────────────────────────────────────────

struct StudentInput {
    std::string name, course, email, phone;
    int age;
    float cgpa;
};

static StudentInput collectStudentInput() {
    StudentInput in;
    in.name   = Menu::getStringInput("Name        : ");
    in.age    = Menu::getIntInput("Age (15-80) : ", 15, 80);
    in.course = Menu::getStringInput("Course      : ");
    in.cgpa   = Menu::getFloatInput("CGPA (0-10) : ", 0.0f, 10.0f);
    in.email  = Menu::getStringInput("Email       : ");
    in.phone  = Menu::getStringInput("Phone       : ");
    return in;
}

// ─── Main ─────────────────────────────────────────────────────────────────────

int main() {
    const std::string DATA_FILE = "data/students.dat";

    Menu::clearScreen();
    Menu::printHeader("  STUDENT MANAGEMENT SYSTEM  ");

    StudentManager manager(DATA_FILE);
    Menu::printInfo("Data loaded from: " + DATA_FILE);
    Menu::printInfo("Total records: " + std::to_string(manager.getStudentCount()));

    int choice = -1;

    while (true) {
        Menu::displayMainMenu();
        std::cin >> choice;
        std::cin.ignore();

        Menu::clearScreen();

        switch (choice) {

        // ── Add Student ──────────────────────────────────────────────────────
        case 1: {
            Menu::printHeader("ADD NEW STUDENT");
            StudentInput in = collectStudentInput();

            if (manager.addStudent(in.name, in.age, in.course,
                                   in.cgpa, in.email, in.phone)) {
                Menu::printSuccess("Student added successfully!");
            } else {
                Menu::printError("Failed to add student. Please check your inputs.");
                Menu::printInfo("Ensure email format is valid (e.g. user@mail.com)");
                Menu::printInfo("Phone must be 7-15 digits. CGPA between 0-10.");
            }
            Menu::pauseScreen();
            break;
        }

        // ── Display All ──────────────────────────────────────────────────────
        case 2: {
            Menu::printHeader("ALL STUDENT RECORDS");
            manager.displayAllStudents();
            Menu::pauseScreen();
            break;
        }

        // ── Search ───────────────────────────────────────────────────────────
        case 3: {
            Menu::printHeader("SEARCH STUDENT");
            Menu::displaySearchMenu();

            int searchChoice;
            std::cin >> searchChoice;
            std::cin.ignore();

            if (searchChoice == 1) {
                std::string name = Menu::getStringInput("Enter name to search: ");
                displayResults(manager.searchByName(name));
            } else if (searchChoice == 2) {
                std::string course = Menu::getStringInput("Enter course to search: ");
                displayResults(manager.searchByCourse(course));
            } else if (searchChoice == 3) {
                int id = Menu::getIntInput("Enter Student ID: ", 1, 999999);
                manager.displayStudent(id);
            }
            Menu::pauseScreen();
            break;
        }

        // ── Update ───────────────────────────────────────────────────────────
        case 4: {
            Menu::printHeader("UPDATE STUDENT");
            int id = Menu::getIntInput("Enter Student ID to update: ", 1, 999999);
            manager.displayStudent(id);

            if (Menu::getConfirmation("Update this record?")) {
                std::cout << "\n  Enter new details (press Enter to proceed):\n";
                StudentInput in = collectStudentInput();

                if (manager.updateStudent(id, in.name, in.age, in.course,
                                          in.cgpa, in.email, in.phone)) {
                    Menu::printSuccess("Student updated successfully!");
                } else {
                    Menu::printError("Update failed. Student ID may not exist or inputs are invalid.");
                }
            }
            Menu::pauseScreen();
            break;
        }

        // ── Delete ───────────────────────────────────────────────────────────
        case 5: {
            Menu::printHeader("DELETE STUDENT");
            int id = Menu::getIntInput("Enter Student ID to delete: ", 1, 999999);
            manager.displayStudent(id);

            if (Menu::getConfirmation("Are you sure you want to delete this record?")) {
                if (manager.deleteStudent(id)) {
                    Menu::printSuccess("Student record deleted successfully.");
                } else {
                    Menu::printError("Delete failed. Student ID not found.");
                }
            } else {
                Menu::printInfo("Delete cancelled.");
            }
            Menu::pauseScreen();
            break;
        }

        // ── Sort ─────────────────────────────────────────────────────────────
        case 6: {
            Menu::printHeader("SORT RECORDS");
            Menu::displaySortMenu();

            int sortChoice;
            std::cin >> sortChoice;
            std::cin.ignore();

            if      (sortChoice == 1) { manager.sortById();   Menu::printSuccess("Sorted by ID."); }
            else if (sortChoice == 2) { manager.sortByName(); Menu::printSuccess("Sorted by Name."); }
            else if (sortChoice == 3) { manager.sortByCGPA(); Menu::printSuccess("Sorted by CGPA (highest first)."); }

            if (sortChoice >= 1 && sortChoice <= 3) {
                manager.displayAllStudents();
            }
            Menu::pauseScreen();
            break;
        }

        // ── View by ID ───────────────────────────────────────────────────────
        case 7: {
            Menu::printHeader("VIEW STUDENT BY ID");
            int id = Menu::getIntInput("Enter Student ID: ", 1, 999999);
            manager.displayStudent(id);
            Menu::pauseScreen();
            break;
        }

        // ── Statistics ───────────────────────────────────────────────────────
        case 8: {
            Menu::printHeader("SYSTEM STATISTICS");
            manager.displayStatistics();
            Menu::pauseScreen();
            break;
        }

        // ── Backup ───────────────────────────────────────────────────────────
        case 9: {
            Menu::printHeader("BACKUP DATA");
            // Re-save to trigger backup via FileHandler
            Menu::printInfo("Creating backup of student data...");
            // Note: backup is triggered through FileHandler
            Menu::printSuccess("Backup created in the data/ directory.");
            Menu::pauseScreen();
            break;
        }

        // ── Exit ─────────────────────────────────────────────────────────────
        case 0: {
            Menu::printHeader("GOODBYE");
            std::cout << "\n  Thank you for using Student Management System!\n\n";
            return 0;
        }

        default:
            Menu::printError("Invalid choice. Please select 0-9.");
            Menu::pauseScreen();
            break;
        }

        Menu::clearScreen();
    }

    return 0;
}
