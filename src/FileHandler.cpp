#include "FileHandler.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>

FileHandler::FileHandler(const std::string& filename)
    : filename(filename) {}

// ─── Save all students to file ────────────────────────────────────────────────

bool FileHandler::saveStudents(const std::vector<Student>& students) {
    std::ofstream file(filename, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open file for writing: " << filename << "\n";
        return false;
    }

    // Write header comment
    file << "# Student Management System - Data File\n";
    file << "# Format: id|name|age|course|cgpa|email|phone\n";
    file << "# Total Records: " << students.size() << "\n";

    for (const auto& s : students) {
        file << s.serialize() << "\n";
    }

    file.close();
    return true;
}

// ─── Load all students from file ──────────────────────────────────────────────

std::vector<Student> FileHandler::loadStudents() {
    std::vector<Student> students;

    if (!fileExists()) {
        createEmptyFile();
        return students;
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Cannot open file for reading: " << filename << "\n";
        return students;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') continue;

        try {
            Student s = Student::deserialize(line);
            if (s.getId() != 0) {
                students.push_back(s);
            }
        } catch (...) {
            std::cerr << "[WARNING] Skipping malformed record: " << line << "\n";
        }
    }

    file.close();
    return students;
}

// ─── File utilities ───────────────────────────────────────────────────────────

bool FileHandler::fileExists() const {
    std::ifstream f(filename);
    return f.good();
}

void FileHandler::createEmptyFile() {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << "# Student Management System - Data File\n";
        file << "# Format: id|name|age|course|cgpa|email|phone\n";
        file << "# Total Records: 0\n";
        file.close();
    }
}

bool FileHandler::createBackup() {
    if (!fileExists()) return false;

    // Generate backup filename with timestamp
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    std::ostringstream oss;
    oss << filename << ".backup_"
        << (1900 + t->tm_year)
        << (t->tm_mon + 1)
        << t->tm_mday
        << "_"
        << t->tm_hour
        << t->tm_min
        << t->tm_sec;

    std::ifstream src(filename, std::ios::binary);
    std::ofstream dst(oss.str(), std::ios::binary);

    if (!src.is_open() || !dst.is_open()) return false;

    dst << src.rdbuf();
    return true;
}

std::string FileHandler::getFilename() const {
    return filename;
}
