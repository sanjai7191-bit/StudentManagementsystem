#ifndef MENU_H
#define MENU_H

#include <string>

namespace Menu {
    // Display menus
    void displayMainMenu();
    void displaySearchMenu();
    void displaySortMenu();

    // Input helpers
    int getIntInput(const std::string& prompt, int min, int max);
    float getFloatInput(const std::string& prompt, float min, float max);
    std::string getStringInput(const std::string& prompt);
    bool getConfirmation(const std::string& prompt);

    // UI utilities
    void clearScreen();
    void pauseScreen();
    void printHeader(const std::string& title);
    void printSeparator(char ch = '=', int width = 70);
    void printSuccess(const std::string& message);
    void printError(const std::string& message);
    void printInfo(const std::string& message);
}

#endif // MENU_H
