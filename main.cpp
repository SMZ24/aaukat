/**
 * main.cpp
 * Student Grade Monitoring System - Simplified Version
 * CSC 307 - Data Structures and Algorithm Analysis, Fall 2025
 */

#include "Student.h"
#include <iostream>
#include <limits>

using namespace std;

// Function declarations
void displayMenu();
void clearInputBuffer();

// External functions from GradeSystem.cpp
extern void addGrade(int id, string name, string course, float grade);
extern bool searchStudent(int id);
extern bool updateGrade(int id, string course, float newGrade);
extern bool deleteStudent(int id);
extern void displayAll();
extern void saveToFile(string filename);
extern void loadFromFile(string filename);

const string DEFAULT_FILE = "grades.csv";

/**
 * MAIN PROGRAM
 * PSEUDOCODE:
 * 1. Display welcome message
 * 2. Try to load existing data
 * 3. Loop until user chooses to exit:
 *    a. Display menu
 *    b. Get user choice
 *    c. Execute corresponding function
 * 4. Ask if user wants to save before exiting
 * 5. Display goodbye message
 */
int main() {
    cout << "\n";
    cout << "====================================================\n";
    cout << "     STUDENT GRADE MONITORING SYSTEM - SIMPLE      \n";
    cout << "         CSC 307 - Fall 2025                       \n";
    cout << "====================================================\n";
    cout << "\nWelcome to the Student Grade Monitoring System!\n";
    
    // Try to load existing data
    cout << "\nAttempting to load data from '" << DEFAULT_FILE << "'...\n";
    loadFromFile(DEFAULT_FILE);
    
    bool running = true;
    while (running) {
        displayMenu();
        
        int choice;
        cout << "\nEnter your choice (1-7): ";
        
        if (!(cin >> choice)) {
            cout << "\n✗ Invalid input! Please enter a number.\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        
        // Process menu choice
        switch (choice) {
            case 1: {
                // Add Grade
                cout << "\n========================================\n";
                cout << "ADD STUDENT/COURSE GRADE\n";
                cout << "========================================\n";
                
                int id;
                string name, course;
                float grade;
                
                cout << "Enter Student ID: ";
                cin >> id;
                clearInputBuffer();
                
                cout << "Enter Student Name: ";
                getline(cin, name);
                
                cout << "Enter Course Name: ";
                getline(cin, course);
                
                cout << "Enter Grade (0-100): ";
                cin >> grade;
                clearInputBuffer();
                
                addGrade(id, name, course, grade);
                break;
            }
            
            case 2: {
                // Search Student
                cout << "\n========================================\n";
                cout << "SEARCH STUDENT\n";
                cout << "========================================\n";
                
                int id;
                cout << "Enter Student ID: ";
                cin >> id;
                clearInputBuffer();
                
                if (!searchStudent(id)) {
                    cout << "\n✗ Student with ID " << id << " not found.\n";
                }
                break;
            }
            
            case 3: {
                // Update Grade
                cout << "\n========================================\n";
                cout << "UPDATE COURSE GRADE\n";
                cout << "========================================\n";
                
                int id;
                string course;
                float newGrade;
                
                cout << "Enter Student ID: ";
                cin >> id;
                clearInputBuffer();
                
                // First show student info
                if (!searchStudent(id)) {
                    break;
                }
                
                cout << "\nEnter Course Name to update: ";
                getline(cin, course);
                
                cout << "Enter New Grade (0-100): ";
                cin >> newGrade;
                clearInputBuffer();
                
                updateGrade(id, course, newGrade);
                break;
            }
            
            case 4: {
                // Delete Student
                cout << "\n========================================\n";
                cout << "DELETE STUDENT RECORD\n";
                cout << "========================================\n";
                
                int id;
                cout << "Enter Student ID: ";
                cin >> id;
                clearInputBuffer();
                
                // Show student info first
                if (!searchStudent(id)) {
                    break;
                }
                
                char confirm;
                cout << "\nAre you sure you want to delete this student? (y/n): ";
                cin >> confirm;
                clearInputBuffer();
                
                if (confirm == 'y' || confirm == 'Y') {
                    deleteStudent(id);
                } else {
                    cout << "\n✗ Deletion cancelled.\n";
                }
                break;
            }
            
            case 5: {
                // Display All
                cout << "\n========================================\n";
                cout << "DISPLAY ALL STUDENTS\n";
                cout << "========================================\n";
                displayAll();
                break;
            }
            
            case 6: {
                // Save to File
                cout << "\n========================================\n";
                cout << "SAVE DATA TO FILE\n";
                cout << "========================================\n";
                
                string filename;
                cout << "Enter filename (or press Enter for '" << DEFAULT_FILE << "'): ";
                getline(cin, filename);
                
                if (filename.empty()) {
                    filename = DEFAULT_FILE;
                }
                
                saveToFile(filename);
                break;
            }
            
            case 7: {
                // Exit
                cout << "\n========================================\n";
                cout << "EXITING PROGRAM\n";
                cout << "========================================\n";
                
                char save;
                cout << "Would you like to save data before exiting? (y/n): ";
                cin >> save;
                clearInputBuffer();
                
                if (save == 'y' || save == 'Y') {
                    saveToFile(DEFAULT_FILE);
                }
                
                cout << "\nThank you for using the Student Grade Monitoring System!\n";
                cout << "Goodbye!\n\n";
                running = false;
                break;
            }
            
            default:
                cout << "\n✗ Invalid choice! Please select 1-7.\n";
        }
    }
    
    return 0;
}

/**
 * DISPLAY MENU
 * Shows all available options to the user
 */
void displayMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "          MAIN MENU                    \n";
    cout << "========================================\n";
    cout << "1. Add Grade (New Student/Course)\n";
    cout << "2. Search Student\n";
    cout << "3. Update Course Grade\n";
    cout << "4. Delete Student Record\n";
    cout << "5. Display All Students\n";
    cout << "6. Save Data to File\n";
    cout << "7. Exit\n";
    cout << "========================================\n";
}

/**
 * CLEAR INPUT BUFFER
 * Clears any remaining input from cin
 */
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

