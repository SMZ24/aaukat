# Project: aaukat - Simplified Student Grade Monitoring System

## What Was Done

✅ **Simplified from complex AVL Tree implementation to basic vector-based system**
✅ **Reduced from 5+ files to just 3 core code files**
✅ **Added clear pseudocode comments throughout**
✅ **Created sample data file (grades.csv)**
✅ **Written comprehensive README**
✅ **Code compiles successfully**
✅ **Git repository initialized and committed**
✅ **Remote configured for GitHub**

## File Structure

```
aaukat/
├── Student.h              # Student structure with GPA calculation
├── GradeSystem.cpp        # Core functions with pseudocode
├── main.cpp               # Simple menu interface
├── grades.csv             # Sample data (storage file)
├── Makefile               # Build configuration
├── README.md              # Documentation
└── .gitignore             # Git ignore rules
```

## Key Features

- **Simple Data Structure**: Uses basic vectors instead of complex AVL trees
- **Clear Pseudocode**: Every major function has pseudocode explaining the algorithm
- **Multiple Courses**: Students can have multiple courses
- **Automatic GPA**: Calculates GPA from all grades (0-4.0 scale)
- **CSV Storage**: Simple file-based persistence
- **User-Friendly**: Clean menu interface with validation

## Operations

1. **Add Grade** - Add student/course (O(n))
2. **Search Student** - Find by ID (O(n))
3. **Update Grade** - Change course grade (O(n))
4. **Delete Student** - Remove entire record (O(n))
5. **Display All** - Show all students sorted (O(n log n))
6. **Save** - Export to CSV (O(n*m))
7. **Load** - Import from CSV (O(n*m))

## Pseudocode Examples

### Add Grade Function
```
1. Search for student by ID
2. If student exists:
   - Add new course and grade to existing student
3. If student doesn't exist:
   - Create new student
   - Add course and grade
4. Display success message
```

### Calculate GPA Function
```
1. If no grades, return 0.0
2. Sum all grades
3. Divide by number of grades
4. Convert to 4.0 scale (divide by 25)
```

## Compilation

```bash
g++ -std=c++11 -Wall -Wextra -o GradeSystem main.cpp GradeSystem.cpp
./GradeSystem
```

Or using Make:
```bash
make
make run
```

## Next Step: Push to GitHub

The browser has been opened to https://github.com/new

**Create the repository:**
1. Repository name: **aaukat**
2. Description: Student Grade Monitoring System - Simple Version (CSC 307)
3. Select: **Public**
4. **DO NOT** check "Add a README file"
5. Click **"Create repository"**

**Then run:**
```bash
git push -u origin main
```

Your code will be live at: **https://github.com/SMZ24/aaukat**

## Differences from Original Project

| Aspect | Original (Complex) | New (Simple) |
|--------|-------------------|--------------|
| Data Structure | AVL Tree (self-balancing) | Vector (simple array) |
| Files | 5+ code files | 3 code files |
| Complexity | O(log n) operations | O(n) operations |
| Code Lines | 800+ lines | ~400 lines |
| Documentation | Multiple MD files | Single README |
| Focus | AVL tree algorithms | Clear pseudocode |

## Why This Is Better for Learning

1. **Easier to Understand**: No complex tree rotations
2. **Clear Pseudocode**: Every function explained step-by-step
3. **Fewer Files**: Less overwhelming for beginners
4. **Focus on Logic**: Emphasis on algorithm understanding, not implementation complexity
5. **Meets Requirements**: Has all the core functionality outlined in the project document

## CSC 307 Requirements Met

✅ Multiple operations (Add, Search, Update, Delete, Display)
✅ Data structure usage (Vector with Student struct)
✅ File I/O (CSV save/load)
✅ Pseudocode documentation
✅ Menu-driven interface
✅ Input validation
✅ Makefile for compilation

---

**Project completed and ready for GitHub upload!**

