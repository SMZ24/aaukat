# Student Grade Monitoring System

**CSC 307 - Data Structures and Algorithm Analysis**  
**Fall 2025**

## Overview

A student grade management system using **AVL Tree** (self-balancing binary search tree) for efficient O(log n) operations, with clear pseudocode documentation.

## Key Features

- ✅ **AVL Tree** - Self-balancing for guaranteed O(log n) performance
- ✅ **Clear Pseudocode** - Every major function documented with pseudocode
- ✅ **Multiple Courses** - Students can have multiple courses
- ✅ **Automatic GPA** - Calculated from all grades (0-4.0 scale)
- ✅ **Auto-Balancing** - Tree rebalances itself after insert/delete
- ✅ **CSV Storage** - File-based persistence
- ✅ **User-Friendly** - Clean menu interface

## Files Structure

```
aaukat/
├── AVLNode.h          # AVL Node class definition
├── AVLNode.cpp        # AVL Node implementation
├── AVLTree.h          # AVL Tree class definition
├── AVLTree.cpp        # AVL Tree with pseudocode
├── main.cpp           # Main program with menu
├── grades.csv         # Data storage
├── Makefile           # Build configuration
└── README.md          # This file
```

## Compilation

### Windows
```bash
g++ -std=c++11 -Wall -Wextra -o GradeSystem main.cpp AVLNode.cpp AVLTree.cpp
GradeSystem.exe
```

### Linux/Mac
```bash
g++ -std=c++11 -Wall -Wextra -o GradeSystem main.cpp AVLNode.cpp AVLTree.cpp
./GradeSystem
```

### Using Make
```bash
make
make run
```

## AVL Tree Operations

### 1. Insert (O(log n))
- Standard BST insertion
- Updates node heights
- Checks balance factor
- Performs rotations if needed (LL, RR, LR, RL)

### 2. Search (O(log n))
- Binary search on student ID
- Left if ID < current, right if ID > current

### 3. Update (O(log n))
- Search for student
- Update course grade
- Recalculate GPA automatically

### 4. Delete (O(log n))
- Standard BST deletion
- Updates heights
- Rebalances tree

### 5. Display (O(n))
- Inorder traversal
- Shows students sorted by ID

## Pseudocode Examples

### Insert with Auto-Balancing
```
1. Perform standard BST insert:
   - If null, create new node
   - If ID < current, go left
   - If ID > current, go right
   - If ID == current, add course

2. Update height of current node

3. Calculate balance factor

4. Check 4 rotation cases:
   a) Left-Left: Right rotation
   b) Right-Right: Left rotation
   c) Left-Right: Left then right rotation
   d) Right-Left: Right then left rotation

5. Return updated node
```

### Search Operation
```
1. If node is null or ID matches, return node
2. If ID < current ID, search left
3. If ID > current ID, search right
```

### Calculate GPA
```
1. If no courses, GPA = 0.0
2. For each course:
   - Convert grade to GPA (A=4.0, B=3.0, C=2.0, D=1.0, F=0.0)
   - Add to total
3. GPA = total / number of courses
```

## Rotations Explained

### Left Rotation (RR Case)
```
    x                y
     \              / \
      y     =>     x   C
     / \            \
    T2  C           T2
```

### Right Rotation (LL Case)
```
      y            x
     /            / \
    x     =>     A   y
   / \              /
  A   T2           T2
```

## Time Complexity

| Operation      | Time Complexity | Reason               |
| -------------- | --------------- | -------------------- |
| Insert         | O(log n)        | AVL tree height      |
| Search         | O(log n)        | Binary search        |
| Update         | O(log n)        | Search + update      |
| Delete         | O(log n)        | Delete + rebalance   |
| Display All    | O(n)            | Visit all nodes      |
| Save to File   | O(n)            | Visit all nodes      |
| Load from File | O(n log n)      | n inserts of O(log n)|

*Where n = number of students*

## Sample Data

The system includes sample data in `grades.csv`:

```csv
StudentID,Name,Course,Grade,GPA
10001,Alice Johnson,Data Structures,95.00,3.80
10001,Alice Johnson,Algorithms,92.00,3.80
10002,Bob Smith,Data Structures,88.00,3.52
10003,Carol White,Algorithms,92.00,3.68
```

## Menu Options

1. **Add Grade** - Insert new student/course (auto-balances tree)
2. **Search Student** - Find student by ID (O(log n))
3. **Update Course Grade** - Change grade for specific course
4. **Delete Record** - Remove course or entire student
5. **Display All Students** - Show all records in sorted order
6. **Save Data to File** - Export to CSV
7. **Exit** - Close program (option to save)

## Why AVL Tree?

| Feature                   | AVL Tree           | Simple Array/Vector |
| ------------------------- | ------------------ | ------------------- |
| Search Time               | O(log n)           | O(n)                |
| Insert Time               | O(log n)           | O(n)                |
| Delete Time               | O(log n)           | O(n)                |
| Sorted Display            | Automatic (inorder)| Need to sort O(n log n)|
| Worst Case Performance    | Guaranteed O(log n)| O(n)                |
| Self-Balancing            | Automatic          | N/A                 |

## CSC 307 Requirements Met

✅ Advanced data structure (AVL Tree)
✅ Self-balancing algorithm implementation  
✅ Clear pseudocode documentation  
✅ O(log n) operations  
✅ Multiple operations (CRUD)  
✅ File I/O (CSV)  
✅ Menu-driven interface  
✅ Input validation  
✅ Makefile for compilation  

## License

Educational project for CSC 307 coursework.
