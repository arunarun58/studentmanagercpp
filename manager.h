#ifndef MANAGER_H
#define MANAGER_H

#include <string>
using namespace std;

bool openDatabase(const string& dbName);
void closeDatabase();
void createTable();
void resetDatabase();
void addStudents();
void viewStudents();
void searchStudents();
void updateStudents();
void deleteStudents();

#endif
