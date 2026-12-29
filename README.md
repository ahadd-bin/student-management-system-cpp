# Student Management System (C++)

A C++ console application to add, view, search, update, and delete student records, with records saved to a text file using file handling so data persists between runs.

## Features

- **Add student** — roll number, name, age, course, and marks, with a duplicate roll-number check
- **View all students** — records displayed in a formatted table
- **Search student** — find a record by roll number
- **Update student** — edit an existing student's details
- **Delete student** — remove a record by roll number
- **File handling** — records are loaded from and saved to `students.txt` automatically
- **Input validation** — invalid menu and numeric entries are handled gracefully
- Simple menu-driven interface that loops until you choose Exit

## How to Compile and Run

You need a C++ compiler such as `g++`.

```bash
g++ -std=c++17 -o student_management main.cpp
./student_management
```

On Windows, run the generated executable instead:

```bat
g++ -std=c++17 -o student_management.exe main.cpp
student_management.exe
```

Then choose an option from the menu:

```text
===== Student Management System =====
1. Add Student
2. View All Students
3. Search Student
4. Update Student
5. Delete Student
6. Exit
```

## Tech Stack

- **Language:** C++ (C++17)
- **Concepts used:** structs, `std::vector`, functions, file handling (`std::ifstream` / `std::ofstream`), formatted output (`<iomanip>`)
- **Libraries:** C++ Standard Library only — no external libraries
- **Data file:** `students.txt` (created automatically on first save)

## Project Structure

```text
student-management-system-cpp/
├── main.cpp     # Complete program source code
└── README.md    # Project documentation
```

## Author

**Ahad Noor** ([@ahadd-bin](https://github.com/ahadd-bin))
