#include "Menu.h"
#include <iostream>
#include <limits>
#include <string>

namespace Menu {

// ─── Display Menus ────────────────────────────────────────────────────────────

void displayMainMenu() {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║     STUDENT MANAGEMENT SYSTEM  v1.0      ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  [1]  Add New Student                    ║\n";
    std::cout << "  ║  [2]  Display All Students               ║\n";
    std::cout << "  ║  [3]  Search Student                     ║\n";
    std::cout << "  ║  [4]  Update Student                     ║\n";
    std::cout << "  ║  [5]  Delete Student                     ║\n";
    std::cout << "  ║  [6]  Sort Records                       ║\n";
    std::cout << "  ║  [7]  View Student by ID                 ║\n";
    std::cout << "  ║  [8]  Statistics                         ║\n";
    std::cout << "  ║  [9]  Backup Data                        ║\n";
    std::cout << "  ║  [0]  Exit                               ║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n";
    std::cout << "  Enter choice: ";
}

void displaySearchMenu() {
    std::cout << "\n";
    std::cout << "  ┌──────────────────────────────┐\n";
    std::cout << "  │         SEARCH OPTIONS        │\n";
    std::cout << "  ├──────────────────────────────┤\n";
    std::cout << "  │  [1]  Search by Name          │\n";
    std::cout << "  │  [2]  Search by Course        │\n";
    std::cout << "  │  [3]  Search by ID            │\n";
    std::cout << "  │  [0]  Back to Main Menu       │\n";
    std::cout << "  └──────────────────────────────┘\n";
    std::cout << "  Enter choice: ";
}

void displaySortMenu() {
    std::cout << "\n";
    std::cout << "  ┌──────────────────────────────┐\n";
    std::cout << "  │          SORT OPTIONS         │\n";
    std::cout << "  ├──────────────────────────────┤\n";
    std::cout << "  │  [1]  Sort by ID              │\n";
    std::cout << "  │  [2]  Sort by Name            │\n";
    std::cout << "  │  [3]  Sort by CGPA (High→Low) │\n";
    std::cout << "  │  [0]  Back to Main Menu       │\n";
    std::cout << "  └──────────────────────────────┘\n";
    std::cout << "  Enter choice: ";
}

// ─── Input Helpers ────────────────────────────────────────────────────────────

int getIntInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << "  " << prompt;
        if (std::cin >> value && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Please enter a number between "
                  << min << " and " << max << ".\n";
    }
}

float getFloatInput(const std::string& prompt, float min, float max) {
    float value;
    while (true) {
        std::cout << "  " << prompt;
        if (std::cin >> value && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Please enter a value between "
                  << min << " and " << max << ".\n";
    }
}

std::string getStringInput(const std::string& prompt) {
    std::string value;
    std::cout << "  " << prompt;
    std::getline(std::cin, value);
    return value;
}

bool getConfirmation(const std::string& prompt) {
    char ch;
    std::cout << "  " << prompt << " (y/n): ";
    std::cin >> ch;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return (ch == 'y' || ch == 'Y');
}

// ─── UI Utilities ─────────────────────────────────────────────────────────────

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    std::cout << "\n  Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printHeader(const std::string& title) {
    printSeparator('=');
    int pad = (70 - (int)title.size()) / 2;
    std::cout << std::string(pad, ' ') << title << "\n";
    printSeparator('=');
}

void printSeparator(char ch, int width) {
    std::cout << std::string(width, ch) << "\n";
}

void printSuccess(const std::string& message) {
    std::cout << "\n  [✓] " << message << "\n";
}

void printError(const std::string& message) {
    std::cout << "\n  [✗] " << message << "\n";
}

void printInfo(const std::string& message) {
    std::cout << "\n  [i] " << message << "\n";
}

} // namespace Menu
