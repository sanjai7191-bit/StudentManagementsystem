# 🎓 Student Management System

A console-based **Student Management System** written in **C++17** that efficiently manages student records using file handling and a clean menu-driven interface.

---

## 📋 Features

| Feature | Description |
|---|---|
| ➕ **Add Student** | Add new students with full validation |
| 📋 **Display All** | View all records in a formatted table |
| 🔍 **Search** | Search by Name, Course, or ID |
| ✏️ **Update** | Edit any student's details |
| 🗑️ **Delete** | Remove records with confirmation prompt |
| 📊 **Sort** | Sort by ID, Name, or CGPA |
| 📈 **Statistics** | View avg/max/min CGPA, avg age, top student |
| 💾 **Persistent Storage** | Auto-saves to file after every change |
| 🔒 **Input Validation** | Email, phone, CGPA, and age validation |
| 🗂️ **Backup** | Timestamped data backup |

---

## 🗂️ Project Structure

```
StudentManagementSystem/
├── src/
│   ├── main.cpp              # Entry point & menu controller
│   ├── Student.cpp           # Student model & serialization
│   ├── FileHandler.cpp       # File I/O (load/save/backup)
│   ├── StudentManager.cpp    # CRUD, search, sort, statistics
│   └── Menu.cpp              # UI helpers & input handlers
├── include/
│   ├── Student.h
│   ├── FileHandler.h
│   ├── StudentManager.h
│   └── Menu.h
├── data/
│   └── students.dat          # Auto-generated data file
├── Makefile                  # Linux/macOS build
├── CMakeLists.txt            # Cross-platform CMake build
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites

- **g++** with C++17 support (`g++ --version`)
- **make** (for Makefile build) or **cmake** (for CMake build)

### Build & Run (Linux / macOS)

```bash
# Clone the repository
git clone https://github.com/YOUR_USERNAME/StudentManagementSystem.git
cd StudentManagementSystem

# Build with Make
make

# Run
./sms
```

### Build & Run (CMake — Windows / macOS / Linux)

```bash
mkdir build && cd build
cmake ..
cmake --build .

# Run (Linux/macOS)
./sms

# Run (Windows)
sms.exe
```

### Build & Run (Windows with g++)

```cmd
g++ -std=c++17 -Iinclude src\main.cpp src\Student.cpp src\FileHandler.cpp src\StudentManager.cpp src\Menu.cpp -o sms.exe
sms.exe
```

---

## 🖥️ Menu Overview

```
╔══════════════════════════════════════════╗
║     STUDENT MANAGEMENT SYSTEM  v1.0      ║
╠══════════════════════════════════════════╣
║  [1]  Add New Student                    ║
║  [2]  Display All Students               ║
║  [3]  Search Student                     ║
║  [4]  Update Student                     ║
║  [5]  Delete Student                     ║
║  [6]  Sort Records                       ║
║  [7]  View Student by ID                 ║
║  [8]  Statistics                         ║
║  [9]  Backup Data                        ║
║  [0]  Exit                               ║
╚══════════════════════════════════════════╝
```

---

## 💾 Data Storage

Records are stored in `data/students.dat` in pipe-delimited format:

```
# Student Management System - Data File
# Format: id|name|age|course|cgpa|email|phone
1001|Alice Johnson|20|Computer Science|9.20|alice@example.com|9876543210
1002|Bob Smith|22|Electronics|7.80|bob@example.com|8765432109
```

---

## ✅ Input Validation

| Field | Validation Rule |
|---|---|
| **Email** | Must contain `@` and a `.` after it |
| **Phone** | 7–15 characters, digits / `+` / `-` / space |
| **CGPA** | Float between `0.0` and `10.0` |
| **Age** | Integer between `15` and `80` |
| **Name / Course** | Must not be empty |

---

## 🧱 Class Design

```
┌──────────────┐       ┌─────────────────┐       ┌──────────────┐
│   Student    │◄──────│ StudentManager  │──────►│ FileHandler  │
│  (Model)     │       │ (Business Logic)│       │  (I/O Layer) │
└──────────────┘       └─────────────────┘       └──────────────┘
                                │
                        ┌───────▼────────┐
                        │  Menu (UI)     │
                        └────────────────┘
```

| Class | Responsibility |
|---|---|
| `Student` | Data model, serialization, validation |
| `FileHandler` | File read/write/backup |
| `StudentManager` | CRUD, search, sort, statistics |
| `Menu` | Display menus, input helpers |

---

## 🛠️ Make Targets

| Command | Description |
|---|---|
| `make` | Build the project |
| `make run` | Build and run |
| `make clean` | Remove build artifacts |
| `make debug` | Build with debug symbols |

---

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/my-feature`
3. Commit your changes: `git commit -m "Add my feature"`
4. Push to the branch: `git push origin feature/my-feature`
5. Open a Pull Request

---

## 📄 License

This project is licensed under the **MIT License** — see [LICENSE](LICENSE) for details.

---

## 👤 Author

**Your Name**  
GitHub: [@YOUR_USERNAME](https://github.com/YOUR_USERNAME)
