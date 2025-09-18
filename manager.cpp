#include <iostream>
#include <sqlite3.h>
#include <iomanip>
#include <limits>
#include "manager.h"

using namespace std;

sqlite3* DB;  // Global database handle

// Open database connection
bool openDatabase(const string& dbName) {
    int exit = sqlite3_open(dbName.c_str(), &DB);
    if (exit) {
        cerr << "Error opening database: " << sqlite3_errmsg(DB) << endl;
        return false;
    }
    return true;
}

// Close database connection
void closeDatabase() {
    sqlite3_close(DB);
}

// Create table if it doesn't exist
void createTable() {
    string sql = "CREATE TABLE IF NOT EXISTS STUDENTS ("
                 "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                 "NAME TEXT NOT NULL, "
                 "DOB TEXT, "
                 "AGE REAL, "
                 "STUDENT_ID INTEGER UNIQUE, "
                 "CLASS REAL, "
                 "RANK REAL, "
                 "ADDRESS TEXT);";

    char* errorMessage;
    int exit = sqlite3_exec(DB, sql.c_str(), nullptr, 0, &errorMessage);
    if (exit != SQLITE_OK) {
        cerr << "Error creating table: " << errorMessage << endl;
        sqlite3_free(errorMessage);
    }
}

// Reset database
void resetDatabase() {
    char* errorMessage;
    string sqlDrop = "DROP TABLE IF EXISTS STUDENTS;";
    int exit = sqlite3_exec(DB, sqlDrop.c_str(), nullptr, 0, &errorMessage);
    if (exit != SQLITE_OK) {
        cerr << "Error dropping table: " << errorMessage << endl;
        sqlite3_free(errorMessage);
    }

    createTable();
    cout << "Database reset successfully." << endl;
}

// Add a student
void addStudents() {
    cout << "\nAdd a new student\n" << endl;

    string studentName, studentDOB, studentAddress;
    double studentAge, studentClass, classRank;
    int studentId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear leftover newline
    cout << "Student Name: ";
    getline(cin, studentName);

    cout << "Date of Birth (YYYY-MM-DD): ";
    getline(cin, studentDOB);

    cout << "Age: ";
    cin >> studentAge;

    cout << "Student ID: ";
    cin >> studentId;

    cout << "Class: ";
    cin >> studentClass;

    cout << "Class Rank: ";
    cin >> classRank;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear newline

    cout << "Address: ";
    getline(cin, studentAddress);

    string sql = "INSERT INTO STUDENTS (NAME, DOB, AGE, STUDENT_ID, CLASS, RANK, ADDRESS) "
                 "VALUES (?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Error preparing statement: " << sqlite3_errmsg(DB) << endl;
        return;
    }

    sqlite3_bind_text(stmt, 1, studentName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, studentDOB.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 3, studentAge);
    sqlite3_bind_int(stmt, 4, studentId);
    sqlite3_bind_double(stmt, 5, studentClass);
    sqlite3_bind_double(stmt, 6, classRank);
    sqlite3_bind_text(stmt, 7, studentAddress.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Error inserting data: " << sqlite3_errmsg(DB) << endl;
    } else {
        cout << "Student added successfully." << endl;
    }

    sqlite3_finalize(stmt);
}

// View all students
void viewStudents() {
    cout << "\n--- Student List ---\n";

    string sql = "SELECT * FROM STUDENTS ORDER BY STUDENT_ID;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Error preparing select: " << sqlite3_errmsg(DB) << endl;
        return;
    }

    cout << left << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(12) << "DOB"
         << setw(5) << "Age"
         << setw(10) << "StudID"
         << setw(8) << "Class"
         << setw(6) << "Rank"
         << setw(20) << "Address" << endl;
    cout << string(86, '-') << endl;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        string dob = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        double age = sqlite3_column_double(stmt, 3);
        int studentId = sqlite3_column_int(stmt, 4);
        double studentClass = sqlite3_column_double(stmt, 5);
        double rank = sqlite3_column_double(stmt, 6);
        string address = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));

        cout << left << setw(5) << id
             << setw(20) << name
             << setw(12) << dob
             << setw(5) << age
             << setw(10) << studentId
             << setw(8) << studentClass
             << setw(6) << rank
             << setw(20) << address << endl;
    }

    sqlite3_finalize(stmt);
}

// Search student by ID
void searchStudents() {
    int searchId;
    cout << "Enter Student ID to search: ";
    cin >> searchId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string sql = "SELECT * FROM STUDENTS WHERE STUDENT_ID = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Error preparing search: " << sqlite3_errmsg(DB) << endl;
        return;
    }

    sqlite3_bind_int(stmt, 1, searchId);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        cout << left << setw(5) << "ID"
             << setw(20) << "Name"
             << setw(12) << "DOB"
             << setw(5) << "Age"
             << setw(10) << "StudID"
             << setw(8) << "Class"
             << setw(6) << "Rank"
             << setw(20) << "Address" << endl;
        cout << string(86, '-') << endl;

        int id = sqlite3_column_int(stmt, 0);
        string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        string dob = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        double age = sqlite3_column_double(stmt, 3);
        int studentId = sqlite3_column_int(stmt, 4);
        double studentClass = sqlite3_column_double(stmt, 5);
        double rank = sqlite3_column_double(stmt, 6);
        string address = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));

        cout << left << setw(5) << id
             << setw(20) << name
             << setw(12) << dob
             << setw(5) << age
             << setw(10) << studentId
             << setw(8) << studentClass
             << setw(6) << rank
             << setw(20) << address << endl;
    } else {
        cout << "No student found with ID " << searchId << "." << endl;
    }

    sqlite3_finalize(stmt);
}

// Update student
void updateStudents() {
    int searchId;
    cout << "Enter Student ID to update: ";
    cin >> searchId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string sqlSelect = "SELECT NAME, DOB, AGE, CLASS, RANK, ADDRESS FROM STUDENTS WHERE STUDENT_ID = ?;";
    sqlite3_stmt* stmtSelect;

    if (sqlite3_prepare_v2(DB, sqlSelect.c_str(), -1, &stmtSelect, nullptr) != SQLITE_OK) {
        cerr << "Error preparing select: " << sqlite3_errmsg(DB) << endl;
        return;
    }

    sqlite3_bind_int(stmtSelect, 1, searchId);

    if (sqlite3_step(stmtSelect) != SQLITE_ROW) {
        cout << "No student found with ID " << searchId << "." << endl;
        sqlite3_finalize(stmtSelect);
        return;
    }

    string oldName = reinterpret_cast<const char*>(sqlite3_column_text(stmtSelect, 0));
    string oldDOB = reinterpret_cast<const char*>(sqlite3_column_text(stmtSelect, 1));
    double oldAge = sqlite3_column_double(stmtSelect, 2);
    double oldClass = sqlite3_column_double(stmtSelect, 3);
    double oldRank = sqlite3_column_double(stmtSelect, 4);
    string oldAddress = reinterpret_cast<const char*>(sqlite3_column_text(stmtSelect, 5));

    sqlite3_finalize(stmtSelect);

    string input;
    cout << "New Name [" << oldName << "]: ";
    getline(cin, input);
    string newName = input.empty() ? oldName : input;

    cout << "New DOB [" << oldDOB << "]: ";
    getline(cin, input);
    string newDOB = input.empty() ? oldDOB : input;

    cout << "New Age [" << oldAge << "]: ";
    getline(cin, input);
    double newAge = input.empty() ? oldAge : stod(input);

    cout << "New Class [" << oldClass << "]: ";
    getline(cin, input);
    double newClass = input.empty() ? oldClass : stod(input);

    cout << "New Rank [" << oldRank << "]: ";
    getline(cin, input);
    double newRank = input.empty() ? oldRank : stod(input);

    cout << "New Address [" << oldAddress << "]: ";
    getline(cin, input);
    string newAddress = input.empty() ? oldAddress : input;

    string sqlUpdate = "UPDATE STUDENTS SET NAME = ?, DOB = ?, AGE = ?, CLASS = ?, RANK = ?, ADDRESS = ? "
                       "WHERE STUDENT_ID = ?;";
    sqlite3_stmt* stmtUpdate;

    if (sqlite3_prepare_v2(DB, sqlUpdate.c_str(), -1, &stmtUpdate, nullptr) != SQLITE_OK) {
        cerr << "Error preparing update: " << sqlite3_errmsg(DB) << endl;
        return;
    }

    sqlite3_bind_text(stmtUpdate, 1, newName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmtUpdate, 2, newDOB.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmtUpdate, 3, newAge);
    sqlite3_bind_double(stmtUpdate, 4, newClass);
    sqlite3_bind_double(stmtUpdate, 5, newRank);
    sqlite3_bind_text(stmtUpdate, 6, newAddress.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmtUpdate, 7, searchId);

    if (sqlite3_step(stmtUpdate) != SQLITE_DONE) {
        cerr << "Error updating student: " << sqlite3_errmsg(DB) << endl;
    } else {
        cout << "Student updated successfully." << endl;
    }

    sqlite3_finalize(stmtUpdate);
}

// Delete student
void deleteStudents() {
    int searchId;
    cout << "Enter Student ID to delete: ";
    cin >> searchId;

    string sql = "DELETE FROM STUDENTS WHERE STUDENT_ID = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Error preparing delete: " << sqlite3_errmsg(DB) << endl;
        return;
    }

    sqlite3_bind_int(stmt, 1, searchId);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Error deleting student: " << sqlite3_errmsg(DB) << endl;
    } else {
        cout << "Student deleted successfully." << endl;
    }

    sqlite3_finalize(stmt);
}
