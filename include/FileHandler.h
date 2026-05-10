#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>
#include "Student.h"

class FileHandler {
private:
    std::string filename;

public:
    explicit FileHandler(const std::string& filename);

    // Core file operations
    bool saveStudents(const std::vector<Student>& students);
    std::vector<Student> loadStudents();
    bool fileExists() const;
    void createEmptyFile();

    // Backup
    bool createBackup();
    std::string getFilename() const;
};

#endif // FILEHANDLER_H
