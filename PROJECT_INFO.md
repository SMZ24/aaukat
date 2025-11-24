# Project: aaukat - Student Grade Monitoring System (AVL Tree)

## What Was Done

✅ **Kept AVL Tree** - Core data structure preserved  
✅ **Added Clear Pseudocode** - Every major function documented  
✅ **Simplified Structure** - 4 main code files + storage  
✅ **Clear Comments** - Easy to understand implementation  
✅ **Compilation Tested** - Builds successfully  
✅ **Git Repository Ready** - Committed and ready to push  

## File Structure

```
aaukat/
├── AVLNode.h              # AVL node with course management
├── AVLNode.cpp            # Node implementation with pseudocode
├── AVLTree.h              # AVL tree class definition
├── AVLTree.cpp            # Tree operations with pseudocode
├── main.cpp               # Simple menu interface
├── grades.csv             # Sample data (storage)
├── Makefile               # Build configuration
└── README.md              # Documentation
```

**Total: 4 code files (2 for Node, 2 for Tree) + main + storage**

## Key Features

- **AVL Tree**: Self-balancing BST with O(log n) operations
- **Pseudocode**: Every major function has clear pseudocode
- **Rotations**: LL, RR, LR, RL rotations explained
- **Multiple Courses**: Students can have multiple courses
- **Automatic GPA**: Calculated from all grades
- **Auto-Balancing**: Tree rebalances after insert/delete
- **CSV Storage**: Simple file persistence

## Operations with Pseudocode

### 1. Insert (O(log n))
```
1. Standard BST insertion
2. Update heights
3. Calculate balance factor
4. Perform rotations if needed (4 cases)
5. Return updated node
```

### 2. Search (O(log n))
```
1. If node null or ID matches, return node
2. If ID < current, search left
3. If ID > current, search right
```

### 3. Delete (O(log n))
```
1. Standard BST deletion
2. Update heights
3. Calculate balance factor
4. Rebalance if necessary
5. Return updated node
```

### 4. Rotations
```
Left Rotation (RR):    Right Rotation (LL):
    x          y           y          x
     \        / \         /          / \
      y  =>  x   C       x    =>    A   y
     / \      \         / \            /
    T2  C     T2       A  T2          T2
```

## Compilation

```bash
g++ -std=c++11 -Wall -Wextra -o GradeSystem main.cpp AVLNode.cpp AVLTree.cpp
./GradeSystem
```

Or use `make`:
```bash
make
make run
```

## Push to GitHub

The repository is ready at: `C:\Users\Hp\Documents\aaukat`

**Steps:**
1. Go to https://github.com/new
2. Repository name: **aaukat**
3. Description: Student Grade Monitoring System - AVL Tree (CSC 307)
4. Select: **Public**
5. **DO NOT** check "Add a README file"
6. Click **"Create repository"**

**Then run:**
```bash
cd C:\Users\Hp\Documents\aaukat
git add .
git commit -m "AVL Tree implementation with pseudocode"
git push -u origin main
```

Your code will be live at: **https://github.com/SMZ24/aaukat**

## Why AVL Tree is Essential

| Aspect              | With AVL Tree    | Without AVL Tree |
| ------------------- | ---------------- | ---------------- |
| Search Time         | O(log n)         | O(n)             |
| Insert Time         | O(log n)         | O(n)             |
| Delete Time         | O(log n)         | O(n)             |
| Balanced?           | Always           | No guarantee     |
| Worst Case          | O(log n)         | O(n)             |
| Data Structure Goal | **ACHIEVED** ✓   | Basic array      |

## CSC 307 Requirements Met

✅ **Advanced Data Structure** - AVL Tree (self-balancing BST)  
✅ **Algorithm Implementation** - Insert, Delete, Rotate, Balance  
✅ **Pseudocode Documentation** - All major functions explained  
✅ **Time Complexity** - O(log n) for all main operations  
✅ **CRUD Operations** - Create, Read, Update, Delete  
✅ **File I/O** - CSV save/load  
✅ **Menu Interface** - User-friendly  
✅ **Input Validation** - Error handling  
✅ **Makefile** - Build automation  

## What Makes This Simple Yet Complete

1. **Clear Structure**: 4 focused code files instead of many scattered files
2. **Pseudocode**: Every major function documented step-by-step
3. **Comments**: Explains the "why" not just the "what"
4. **Organized**: Node operations in AVLNode, tree operations in AVLTree
5. **Clean Main**: Simple menu without cluttering the core logic

## Differences from Original Complex Version

| Aspect             | Original Complex        | This Simplified      |
| ------------------ | ----------------------- | -------------------- |
| Files              | 7+ files                | 4 core files         |
| Documentation      | Multiple MD files       | Focused README       |
| Code Style         | Verbose                 | Clean & commented    |
| Pseudocode         | Minimal                 | **Comprehensive**    |
| Focus              | Feature-rich            | Clear & educational  |
| Core AVL Tree      | **YES** ✓               | **YES** ✓            |
| O(log n) Ops       | **YES** ✓               | **YES** ✓            |

---

**Project completed with AVL Tree intact and ready for GitHub!**
