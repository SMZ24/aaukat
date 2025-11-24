# Student Grade Monitoring System - Simple Version

**CSC 307 - Data Structures and Algorithm Analysis**  
**Fall 2025**

## Overview

A simplified student grade management system with clear pseudocode and basic operations.

## Features

- ✅ Add student grades
- 🔍 Search students by ID
- 📝 Update grades
- 🗑️ Delete student records
- 📊 Display all students
- 💾 Save/Load from CSV file
- 📈 Automatic GPA calculation

## Files

- `Student.h` - Student data structure
- `GradeSystem.cpp` - Core functions with pseudocode
- `main.cpp` - Menu interface
- `grades.csv` - Data storage (created when saving)

## Compilation

### Windows (PowerShell/CMD)
```bash
g++ -o GradeSystem main.cpp GradeSystem.cpp
GradeSystem.exe
```

### Linux/Mac
```bash
g++ -o GradeSystem main.cpp GradeSystem.cpp
./GradeSystem
```

### Using Make
```bash
make
make run
```

## Usage

1. Run the program
2. Choose from menu options (1-7)
3. Follow prompts to add, search, update, or delete records
4. Save data to file before exiting

## Operations Explained

### Add Grade
- Adds new student or new course to existing student
- Automatically calculates GPA

### Search Student
- Finds student by ID
- Displays all courses and grades

### Update Grade
- Changes grade for a specific course
- Recalculates GPA

### Delete Student
- Removes entire student record
- Requires confirmation

### Display All
- Shows all students sorted by ID
- Displays all courses for each student

### Save/Load
- CSV format: StudentID,Name,Course,Grade,GPA
- Auto-saves all data
- Loads on startup if file exists

## Sample Data

Create a `grades.csv` file:

```csv
StudentID,Name,Course,Grade,GPA
101,Alice Johnson,Math,95.00,3.80
101,Alice Johnson,Physics,90.00,3.80
102,Bob Smith,Chemistry,88.00,3.52
103,Carol White,Biology,92.00,3.68
```

## Algorithm Complexity

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|------------------|
| Add       | O(n)           | O(1)             |
| Search    | O(n)           | O(1)             |
| Update    | O(n)           | O(1)             |
| Delete    | O(n)           | O(1)             |
| Display   | O(n log n)     | O(1)             |
| Save      | O(n*m)         | O(1)             |
| Load      | O(n*m)         | O(n)             |

*Where n = number of students, m = average courses per student*

## License

Educational project for CSC 307 coursework.

