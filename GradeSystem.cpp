/**
 * GradeSystem.cpp
 * Simple Grade Management Functions
 * CSC 307 - Data Structures and Algorithm Analysis
 */

#include "Student.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Global vector to store all students
vector<Student> students;

/**
 * ADD STUDENT/COURSE
 * PSEUDOCODE:
 * 1. Search for student by ID
 * 2. If student exists:
 *    - Add new course and grade to existing student
 * 3. If student doesn't exist:
 *    - Create new student
 *    - Add course and grade
 * 4. Display success message
 */
void addGrade(int id, string name, string course, float grade) {
    // Search for existing student
    for (auto &student : students) {
        if (student.id == id) {
            // Student found, add course
            student.courses.push_back(course);
            student.grades.push_back(grade);
            cout << "\n✓ Course added to existing student!\n";
            cout << "Updated GPA: " << fixed << setprecision(2) 
                 << student.calculateGPA() << endl;
            return;
        }
    }
    
    // Student not found, create new
    Student newStudent(id, name);
    newStudent.courses.push_back(course);
    newStudent.grades.push_back(grade);
    students.push_back(newStudent);
    cout << "\n✓ New student added successfully!\n";
    cout << "GPA: " << fixed << setprecision(2) 
         << newStudent.calculateGPA() << endl;
}

/**
 * SEARCH STUDENT
 * PSEUDOCODE:
 * 1. Loop through all students
 * 2. If ID matches:
 *    - Display all student information
 *    - Display all courses and grades
 *    - Return true
 * 3. If not found, return false
 */
bool searchStudent(int id) {
    for (const auto &student : students) {
        if (student.id == id) {
            // Student found, display info
            cout << "\n✓ Student Found!\n";
            cout << string(70, '-') << endl;
            cout << "Student ID: " << student.id << endl;
            cout << "Name: " << student.name << endl;
            cout << "Overall GPA: " << fixed << setprecision(2) 
                 << student.calculateGPA() << endl;
            cout << "Total Courses: " << student.courses.size() << endl;
            cout << string(70, '-') << endl;
            
            cout << "\nCourses:\n";
            cout << left << setw(40) << "  Course Name" 
                 << setw(15) << "Grade" << endl;
            cout << "  " << string(50, '-') << endl;
            
            for (size_t i = 0; i < student.courses.size(); i++) {
                cout << "  " << left << setw(40) << student.courses[i] 
                     << setw(15) << fixed << setprecision(2) 
                     << student.grades[i] << endl;
            }
            cout << string(70, '-') << endl;
            return true;
        }
    }
    return false;
}

/**
 * UPDATE GRADE
 * PSEUDOCODE:
 * 1. Find student by ID
 * 2. If student found:
 *    - Find course in student's course list
 *    - If course found, update grade
 *    - Recalculate GPA
 *    - Return true
 * 3. Return false if student or course not found
 */
bool updateGrade(int id, string course, float newGrade) {
    for (auto &student : students) {
        if (student.id == id) {
            // Student found, search for course
            for (size_t i = 0; i < student.courses.size(); i++) {
                if (student.courses[i] == course) {
                    // Course found, update grade
                    student.grades[i] = newGrade;
                    cout << "\n✓ Grade updated successfully!\n";
                    cout << "Updated GPA: " << fixed << setprecision(2) 
                         << student.calculateGPA() << endl;
                    return true;
                }
            }
            cout << "\n✗ Course not found for this student.\n";
            return false;
        }
    }
    cout << "\n✗ Student not found.\n";
    return false;
}

/**
 * DELETE STUDENT
 * PSEUDOCODE:
 * 1. Loop through students vector
 * 2. If ID matches:
 *    - Remove student from vector
 *    - Return true
 * 3. Return false if not found
 */
bool deleteStudent(int id) {
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->id == id) {
            students.erase(it);
            cout << "\n✓ Student deleted successfully!\n";
            return true;
        }
    }
    cout << "\n✗ Student not found.\n";
    return false;
}

/**
 * DISPLAY ALL STUDENTS
 * PSEUDOCODE:
 * 1. If no students, display message and return
 * 2. Sort students by ID
 * 3. Loop through all students
 * 4. Display each student's information and courses
 */
void displayAll() {
    if (students.empty()) {
        cout << "\n✗ No student records found.\n";
        return;
    }
    
    // Sort students by ID
    sort(students.begin(), students.end(), 
         [](const Student &a, const Student &b) { return a.id < b.id; });
    
    cout << "\n";
    cout << string(80, '=') << endl;
    cout << "STUDENT GRADE RECORDS (Total: " << students.size() << ")\n";
    cout << string(80, '=') << endl;
    
    for (const auto &student : students) {
        cout << "\nID: " << student.id << " | Name: " << student.name 
             << " | GPA: " << fixed << setprecision(2) 
             << student.calculateGPA() << endl;
        cout << "Courses (" << student.courses.size() << "):\n";
        for (size_t i = 0; i < student.courses.size(); i++) {
            cout << "  - " << student.courses[i] << ": " 
                 << fixed << setprecision(2) << student.grades[i] << endl;
        }
        cout << string(80, '-') << endl;
    }
}

/**
 * SAVE TO FILE
 * PSEUDOCODE:
 * 1. Open file for writing
 * 2. Write header line (CSV format)
 * 3. Loop through all students
 * 4. For each student, loop through all courses
 * 5. Write: StudentID,Name,Course,Grade,GPA
 * 6. Close file
 */
void saveToFile(string filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        cout << "\n✗ Error: Could not create file '" << filename << "'\n";
        return;
    }
    
    // Write header
    file << "StudentID,Name,Course,Grade,GPA\n";
    
    // Write each student's data
    for (const auto &student : students) {
        float gpa = student.calculateGPA();
        for (size_t i = 0; i < student.courses.size(); i++) {
            file << student.id << ","
                 << student.name << ","
                 << student.courses[i] << ","
                 << fixed << setprecision(2) << student.grades[i] << ","
                 << fixed << setprecision(2) << gpa << "\n";
        }
    }
    
    file.close();
    cout << "\n✓ Data saved successfully to '" << filename << "'!\n";
    cout << "Total records saved: " << students.size() << " students\n";
}

/**
 * LOAD FROM FILE
 * PSEUDOCODE:
 * 1. Open file for reading
 * 2. Skip header line
 * 3. Clear current students vector
 * 4. Read each line
 * 5. Parse CSV: StudentID,Name,Course,Grade,GPA
 * 6. Add student/course using addGrade function
 * 7. Close file
 * 8. Display success message with count
 */
void loadFromFile(string filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        cout << "\n✗ Error: Could not open file '" << filename << "'\n";
        cout << "Tip: Make sure the file exists in the current directory.\n";
        return;
    }
    
    // Clear existing data
    students.clear();
    
    string line;
    // Skip header line
    getline(file, line);
    
    int count = 0;
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, course, gradeStr, gpaStr;
        
        // Parse CSV line
        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, course, ',');
        getline(ss, gradeStr, ',');
        getline(ss, gpaStr, ',');
        
        try {
            int id = stoi(idStr);
            float grade = stof(gradeStr);
            addGrade(id, name, course, grade);
            count++;
        } catch (...) {
            cout << "Warning: Skipped invalid line: " << line << endl;
        }
    }
    
    file.close();
    cout << "\n✓ Data loaded successfully from '" << filename << "'!\n";
    cout << "Total records loaded: " << count << " course entries\n";
    cout << "Total students: " << students.size() << endl;
}

