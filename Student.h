/**
 * Student.h
 * Simple Student Structure
 * CSC 307 - Data Structures and Algorithm Analysis
 */

#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

using namespace std;

// Simple structure to hold student information
struct Student {
    int id;
    string name;
    vector<string> courses;
    vector<float> grades;
    
    // Default constructor
    Student() : id(0), name("") {}
    
    // Parameterized constructor
    Student(int studentId, string studentName) 
        : id(studentId), name(studentName) {}
    
    // Calculate GPA from all grades
    // PSEUDOCODE:
    // 1. If no grades, return 0.0
    // 2. Sum all grades
    // 3. Divide by number of grades
    // 4. Convert to 4.0 scale (divide by 25)
    float calculateGPA() const {
        if (grades.empty()) return 0.0;
        
        float sum = 0;
        for (float grade : grades) {
            sum += grade;
        }
        float average = sum / grades.size();
        return average / 25.0;  // Convert 0-100 to 0-4.0 scale
    }
};

#endif // STUDENT_H

