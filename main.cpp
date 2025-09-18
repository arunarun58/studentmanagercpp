#include <iostream>
#include "manager.h"

using namespace std;

int main() {
    // Open the database
    if (!openDatabase("students.db")) {
        cerr << "Exiting program due to database error." << endl;
        return 1;
    }

    // Create table if it doesn't exist
    createTable();

    int choice;

    do {
        // Display menu
        cout << "\nStudent Management System\n";
        cout << "-------------------------\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student by ID\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Reset Database\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // Handle invalid input
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        // Execute selected option
        switch (choice) {
            case 1:
                addStudents();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudents();
                break;
            case 4:
                updateStudents();
                break;
            case 5:
                deleteStudents();
                break;
            case 6:
                resetDatabase();
                break;
            case 7:
                cout << "Exiting program... Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 7." << endl;
        }

    } while (choice != 7);

    // Close the database
    closeDatabase();

    return 0;
}
