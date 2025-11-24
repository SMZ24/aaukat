/**
 * main.cpp
 * Student Grade Monitoring System
 * CSC 307 - Data Structures and Algorithm Analysis, Fall 2025
 * 
 * Main program using AVL Tree for O(log n) operations
 */

#include "AVLTree.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

// Function prototypes
void displayMenu();
void addGrade(AVLTree &tree);
void searchStudent(AVLTree &tree);
void updateGrade(AVLTree &tree);
void deleteRecord(AVLTree &tree);
void clearInputBuffer();

const string DEFAULT_FILENAME = "grades.csv";

int main() {
  AVLTree gradeTree;
  
  cout << "\n";
  cout << string(60, '=') << endl;
  cout << "  STUDENT GRADE MONITORING SYSTEM" << endl;
  cout << "  CSC 307 - Fall 2025" << endl;
  cout << string(60, '=') << endl;
  cout << "\nUsing AVL Tree for O(log n) operations!\n";
  
  // Load existing data
  cout << "\nLoading data from '" << DEFAULT_FILENAME << "'...\n";
  gradeTree.loadFromFile(DEFAULT_FILENAME);
  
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
    
    switch (choice) {
      case 1:
        addGrade(gradeTree);
        break;
      case 2:
        searchStudent(gradeTree);
        break;
      case 3:
        updateGrade(gradeTree);
        break;
      case 4:
        deleteRecord(gradeTree);
        break;
      case 5:
        gradeTree.display();
        break;
      case 6:
        gradeTree.saveToFile(DEFAULT_FILENAME);
        break;
      case 7:
        cout << "\n" << string(40, '=') << endl;
        cout << "EXITING PROGRAM" << endl;
        cout << string(40, '=') << endl;
        
        char save;
        cout << "Save data before exiting? (y/n): ";
        cin >> save;
        
        if (save == 'y' || save == 'Y') {
          gradeTree.saveToFile(DEFAULT_FILENAME);
        }
        
        cout << "\nThank you for using the Grade Monitoring System!\n";
        cout << "Goodbye!\n\n";
        running = false;
        break;
      default:
        cout << "\n✗ Invalid choice! Please select 1-7.\n";
    }
  }
  
  return 0;
}

void displayMenu() {
  cout << "\n";
  cout << string(40, '=') << endl;
  cout << "  MAIN MENU" << endl;
  cout << string(40, '=') << endl;
  cout << "1. Add Grade (New Student/Course)\n";
  cout << "2. Search Student\n";
  cout << "3. Update Course Grade\n";
  cout << "4. Delete Record\n";
  cout << "5. Display All Students\n";
  cout << "6. Save Data to File\n";
  cout << "7. Exit\n";
  cout << string(40, '=') << endl;
}

void addGrade(AVLTree &tree) {
  cout << "\n" << string(40, '=') << endl;
  cout << "ADD STUDENT/COURSE GRADE" << endl;
  cout << string(40, '=') << endl;
  
  int id;
  string name, course;
  float grade;
  
  cout << "Enter Student ID: ";
  while (!(cin >> id) || id <= 0) {
    cout << "Invalid! Enter positive integer: ";
    clearInputBuffer();
  }
  clearInputBuffer();
  
  // Check if student exists
  AVLNode *existing = tree.search(id);
  
  if (existing != nullptr) {
    cout << "\n✓ Student exists: " << existing->getName() << endl;
    cout << "Current GPA: " << fixed << setprecision(2) 
         << existing->getGPA() << endl;
    cout << "Adding new course...\n\n";
    name = existing->getName();
  } else {
    cout << "Enter Student Name: ";
    getline(cin, name);
  }
  
  cout << "Enter Course Name: ";
  getline(cin, course);
  
  cout << "Enter Grade (0-100): ";
  while (!(cin >> grade) || grade < 0 || grade > 100) {
    cout << "Invalid! Enter grade 0-100: ";
    clearInputBuffer();
  }
  clearInputBuffer();
  
  tree.insert(id, name, course, grade);
  
  if (existing == nullptr) {
    cout << "\n✓ New student added successfully!\n";
  }
  
  AVLNode *student = tree.search(id);
  if (student != nullptr) {
    cout << "Updated GPA: " << fixed << setprecision(2) 
         << student->getGPA() << endl;
    cout << "Total courses: " << student->getCourseCount() << endl;
  }
}

void searchStudent(AVLTree &tree) {
  cout << "\n" << string(40, '=') << endl;
  cout << "SEARCH STUDENT" << endl;
  cout << string(40, '=') << endl;
  
  int id;
  cout << "Enter Student ID: ";
  
  while (!(cin >> id) || id <= 0) {
    cout << "Invalid! Enter positive integer: ";
    clearInputBuffer();
  }
  clearInputBuffer();
  
  AVLNode *result = tree.search(id);
  
  if (result != nullptr) {
    cout << "\n✓ Student Found!\n";
    cout << string(60, '-') << endl;
    cout << "Student ID: " << result->getStudentID() << endl;
    cout << "Name: " << result->getName() << endl;
    cout << "Overall GPA: " << fixed << setprecision(2) 
         << result->getGPA() << endl;
    cout << "Total Courses: " << result->getCourseCount() << endl;
    cout << string(60, '-') << endl;
    
    cout << "\nCourses:\n";
    for (const auto &course : result->getCourses()) {
      cout << "  - " << course.courseName << ": " 
           << fixed << setprecision(2) << course.grade << endl;
    }
    cout << string(60, '-') << endl;
  } else {
    cout << "\n✗ Student with ID " << id << " not found.\n";
  }
}

void updateGrade(AVLTree &tree) {
  cout << "\n" << string(40, '=') << endl;
  cout << "UPDATE COURSE GRADE" << endl;
  cout << string(40, '=') << endl;
  
  int id;
  cout << "Enter Student ID: ";
  while (!(cin >> id) || id <= 0) {
    cout << "Invalid! Enter positive integer: ";
    clearInputBuffer();
  }
  clearInputBuffer();
  
  AVLNode *student = tree.search(id);
  if (student == nullptr) {
    cout << "\n✗ Student with ID " << id << " not found.\n";
    return;
  }
  
  cout << "\nStudent: " << student->getName() << endl;
  cout << "Current GPA: " << fixed << setprecision(2) 
       << student->getGPA() << endl;
  cout << "\nCurrent Courses:\n";
  int i = 1;
  for (const auto &course : student->getCourses()) {
    cout << "  " << i++ << ". " << course.courseName 
         << " - " << fixed << setprecision(2) << course.grade << endl;
  }
  
  string courseName;
  cout << "\nEnter Course Name to update: ";
  getline(cin, courseName);
  
  if (!student->hasCourse(courseName)) {
    cout << "\n✗ Course '" << courseName << "' not found.\n";
    return;
  }
  
  float newGrade;
  cout << "Enter New Grade (0-100): ";
  while (!(cin >> newGrade) || newGrade < 0 || newGrade > 100) {
    cout << "Invalid! Enter grade 0-100: ";
    clearInputBuffer();
  }
  clearInputBuffer();
  
  if (tree.updateCourse(id, courseName, newGrade)) {
    cout << "\n✓ Grade updated successfully!\n";
    cout << "Updated GPA: " << fixed << setprecision(2) 
         << student->getGPA() << endl;
  } else {
    cout << "\n✗ Update failed.\n";
  }
}

void deleteRecord(AVLTree &tree) {
  cout << "\n" << string(40, '=') << endl;
  cout << "DELETE RECORD" << endl;
  cout << string(40, '=') << endl;
  
  int id;
  cout << "Enter Student ID: ";
  
  while (!(cin >> id) || id <= 0) {
    cout << "Invalid! Enter positive integer: ";
    clearInputBuffer();
  }
  clearInputBuffer();
  
  AVLNode *student = tree.search(id);
  if (student == nullptr) {
    cout << "\n✗ Student with ID " << id << " not found.\n";
    return;
  }
  
  cout << "\nStudent: " << student->getName() << endl;
  cout << "Total Courses: " << student->getCourseCount() << endl;
  
  cout << "\nWhat would you like to delete?\n";
  cout << "1. Delete a specific course\n";
  cout << "2. Delete entire student record\n";
  cout << "Enter choice (1-2): ";
  
  int choice;
  if (!(cin >> choice)) {
    cout << "Invalid input!\n";
    clearInputBuffer();
    return;
  }
  clearInputBuffer();
  
  if (choice == 1) {
    if (student->getCourseCount() == 1) {
      cout << "\n✗ Cannot delete only course. Delete student instead.\n";
      return;
    }
    
    cout << "\nCourses:\n";
    int i = 1;
    for (const auto &course : student->getCourses()) {
      cout << "  " << i++ << ". " << course.courseName << endl;
    }
    
    string courseName;
    cout << "\nEnter Course Name to delete: ";
    getline(cin, courseName);
    
    char confirm;
    cout << "Delete course '" << courseName << "'? (y/n): ";
    cin >> confirm;
    clearInputBuffer();
    
    if (confirm == 'y' || confirm == 'Y') {
      if (tree.deleteCourse(id, courseName)) {
        cout << "\n✓ Course deleted successfully!\n";
        cout << "Updated GPA: " << fixed << setprecision(2) 
             << student->getGPA() << endl;
      } else {
        cout << "\n✗ Course deletion failed.\n";
      }
    } else {
      cout << "\n✗ Deletion cancelled.\n";
    }
    
  } else if (choice == 2) {
    char confirm;
    cout << "\nDelete entire student record? (y/n): ";
    cin >> confirm;
    clearInputBuffer();
    
    if (confirm == 'y' || confirm == 'Y') {
      tree.deleteStudent(id);
      cout << "\n✓ Student record deleted successfully!\n";
    } else {
      cout << "\n✗ Deletion cancelled.\n";
    }
  } else {
    cout << "\nInvalid choice!\n";
  }
}

void clearInputBuffer() {
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
