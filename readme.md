
```markdown
# Student Management System

A simple console-based **Student Management System** built in C++ using **SQLite** as the database. This program allows you to **add, view, search, update, and delete student records**, as well as reset the database.

---

## Features

- Add new student records
- View all students in a tabular format
- Search a student by ID
- Update student details
- Delete student records
- Reset the database (drops and recreates the table)
- Persistent storage using SQLite

---

## Prerequisites

- C++ compiler (GCC, Clang, or MSVC)
- SQLite3 library installed

---

## Project Structure

```

StudentManagementSystem/
│
├─ main.cpp           # Main program with menu interface
├─ manager.h          # Header file with function declarations
├─ manager.cpp        # Database and CRUD operations
└─ students.db        # SQLite database file (created automatically)

````

---

## How to Build and Run

### Windows (using MinGW)

1. Install [MinGW](https://www.mingw-w64.org/) if you don't have it.
2. Make sure `sqlite3.dll` is in your project folder or accessible via PATH.
3. Open Command Prompt in your project directory.
4. Compile the code:

```bash
g++ main.cpp manager.cpp -o StudentManagementSystem -lsqlite3
````

5. Run the program:

```bash
StudentManagementSystem.exe
```

---

### Mac (using Terminal)

1. Install Xcode Command Line Tools:

```bash
xcode-select --install
```

2. Install SQLite3 (if not installed):

```bash
brew install sqlite3
```

3. Open Terminal in your project directory.
4. Compile the code:

```bash
g++ main.cpp manager.cpp -o StudentManagementSystem -lsqlite3
```

5. Run the program:

```bash
./StudentManagementSystem
```

---

## Usage

1. Launch the program.
2. Choose an option from the menu:

```
1. Add Student
2. View All Students
3. Search Student by ID
4. Update Student
5. Delete Student
6. Reset Database
7. Exit
```

3. Follow prompts to enter student information.
4. Student data is stored in `students.db` in the project folder.

---

## Notes

* Make sure SQLite3 is installed and properly linked with your compiler.
* The program automatically creates the `STUDENTS` table if it does not exist.
* Updating or deleting requires the **Student ID**.

---

## License

This project is open-source and free to use.


