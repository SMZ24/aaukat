/**
 * AVLTree.cpp
 * AVL Tree implementation with pseudocode
 */

#include "AVLTree.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() { destroyTree(root); }

/**
 * DESTROY TREE (Recursive)
 * PSEUDOCODE:
 * 1. If node is null, return
 * 2. Destroy left subtree
 * 3. Destroy right subtree
 * 4. Delete current node
 */
void AVLTree::destroyTree(AVLNode *node) {
  if (node != nullptr) {
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
  }
}

bool AVLTree::isEmpty() const { return root == nullptr; }

// ==================== HELPER FUNCTIONS ====================

int AVLTree::getHeight(AVLNode *node) {
  return (node == nullptr) ? 0 : node->height;
}

/**
 * GET BALANCE FACTOR
 * PSEUDOCODE:
 * Balance = Height(Left) - Height(Right)
 * - Balance > 1: Left-heavy
 * - Balance < -1: Right-heavy
 * - Balance in [-1, 1]: Balanced
 */
int AVLTree::getBalance(AVLNode *node) {
  if (node == nullptr) return 0;
  return getHeight(node->left) - getHeight(node->right);
}

/**
 * LEFT ROTATION
 * PSEUDOCODE:
 *     x                y
 *      \              / \
 *       y     =>     x   C
 *      / \            \
 *     T2  C           T2
 * 
 * 1. Save y = x->right
 * 2. Save T2 = y->left
 * 3. y->left = x
 * 4. x->right = T2
 * 5. Update heights
 * 6. Return new root (y)
 */
AVLNode *AVLTree::rotateLeft(AVLNode *x) {
  AVLNode *y = x->right;
  AVLNode *T2 = y->left;
  
  y->left = x;
  x->right = T2;
  
  x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
  y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
  
  return y;
}

/**
 * RIGHT ROTATION
 * PSEUDOCODE:
 *       y            x
 *      /            / \
 *     x     =>     A   y
 *    / \              /
 *   A   T2           T2
 * 
 * 1. Save x = y->left
 * 2. Save T2 = x->right
 * 3. x->right = y
 * 4. y->left = T2
 * 5. Update heights
 * 6. Return new root (x)
 */
AVLNode *AVLTree::rotateRight(AVLNode *y) {
  AVLNode *x = y->left;
  AVLNode *T2 = x->right;
  
  x->right = y;
  y->left = T2;
  
  y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
  x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
  
  return x;
}

AVLNode *AVLTree::findMinNode(AVLNode *node) {
  AVLNode *current = node;
  while (current->left != nullptr) {
    current = current->left;
  }
  return current;
}

// ==================== INSERT OPERATION ====================

void AVLTree::insert(int student_ID, const std::string &name,
                     const std::string &course, float grade) {
  root = insertHelper(root, student_ID, name, course, grade);
}

/**
 * INSERT WITH AUTO-BALANCING
 * PSEUDOCODE:
 * 1. Perform standard BST insert:
 *    - If null, create new node
 *    - If ID < current, go left
 *    - If ID > current, go right
 *    - If ID == current, add course to existing student
 * 
 * 2. Update height of current node
 * 
 * 3. Calculate balance factor
 * 
 * 4. Check 4 rotation cases:
 *    a) Left-Left: Right rotation
 *    b) Right-Right: Left rotation
 *    c) Left-Right: Left rotation on left child, then right rotation
 *    d) Right-Left: Right rotation on right child, then left rotation
 * 
 * 5. Return updated node
 */
AVLNode *AVLTree::insertHelper(AVLNode *node, int student_ID,
                               const std::string &name,
                               const std::string &course, float grade) {
  // Step 1: Standard BST insertion
  if (node == nullptr) {
    return new AVLNode(student_ID, name, course, grade);
  }
  
  if (student_ID < node->student_ID) {
    node->left = insertHelper(node->left, student_ID, name, course, grade);
  } else if (student_ID > node->student_ID) {
    node->right = insertHelper(node->right, student_ID, name, course, grade);
  } else {
    // Student exists - add course
    if (!node->hasCourse(course)) {
      node->addCourse(course, grade);
    }
    return node;
  }
  
  // Step 2: Update height
  node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
  
  // Step 3: Get balance factor
  int balance = getBalance(node);
  
  // Step 4: Balance the tree (4 cases)
  
  // Left-Left Case
  if (balance > 1 && student_ID < node->left->student_ID) {
    return rotateRight(node);
  }
  
  // Right-Right Case
  if (balance < -1 && student_ID > node->right->student_ID) {
    return rotateLeft(node);
  }
  
  // Left-Right Case
  if (balance > 1 && student_ID > node->left->student_ID) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  }
  
  // Right-Left Case
  if (balance < -1 && student_ID < node->right->student_ID) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }
  
  return node;
}

// ==================== SEARCH OPERATION ====================

AVLNode *AVLTree::search(int student_ID) {
  return searchHelper(root, student_ID);
}

/**
 * SEARCH (Recursive)
 * PSEUDOCODE:
 * 1. If node is null or ID matches, return node
 * 2. If ID < current ID, search left
 * 3. If ID > current ID, search right
 * Time Complexity: O(log n)
 */
AVLNode *AVLTree::searchHelper(AVLNode *node, int student_ID) {
  if (node == nullptr || node->student_ID == student_ID) {
    return node;
  }
  
  if (student_ID < node->student_ID) {
    return searchHelper(node->left, student_ID);
  }
  
  return searchHelper(node->right, student_ID);
}

// ==================== UPDATE OPERATION ====================

/**
 * UPDATE COURSE GRADE
 * PSEUDOCODE:
 * 1. Search for student by ID
 * 2. If found, update the course grade
 * 3. GPA is automatically recalculated
 * 4. Return true if successful
 */
bool AVLTree::updateCourse(int student_ID, const std::string &courseName,
                           float newGrade) {
  AVLNode *student = search(student_ID);
  
  if (student != nullptr) {
    return student->updateCourse(courseName, newGrade);
  }
  
  return false;
}

// ==================== DELETE OPERATIONS ====================

bool AVLTree::deleteCourse(int student_ID, const std::string &courseName) {
  AVLNode *student = search(student_ID);
  
  if (student == nullptr) {
    return false;
  }
  
  if (student->getCourseCount() == 1) {
    std::cout << "Cannot delete only course. Delete student instead.\n";
    return false;
  }
  
  return student->deleteCourse(courseName);
}

void AVLTree::deleteStudent(int student_ID) {
  root = deleteHelper(root, student_ID);
}

/**
 * DELETE STUDENT WITH AUTO-BALANCING
 * PSEUDOCODE:
 * 1. Perform standard BST deletion:
 *    - If ID < current, go left
 *    - If ID > current, go right
 *    - If ID == current:
 *      a) No left child: return right child
 *      b) No right child: return left child
 *      c) Two children: find min in right subtree, copy data, delete min
 * 
 * 2. Update height
 * 
 * 3. Calculate balance factor
 * 
 * 4. Rebalance if necessary (4 cases like insert)
 * 
 * 5. Return updated node
 */
AVLNode *AVLTree::deleteHelper(AVLNode *node, int student_ID) {
  if (node == nullptr) {
    return node;
  }
  
  // Step 1: Standard BST deletion
  if (student_ID < node->student_ID) {
    node->left = deleteHelper(node->left, student_ID);
  } else if (student_ID > node->student_ID) {
    node->right = deleteHelper(node->right, student_ID);
  } else {
    // Node found - delete it
    
    // Case 1: One or no child
    if (node->left == nullptr) {
      AVLNode *temp = node->right;
      delete node;
      return temp;
    } else if (node->right == nullptr) {
      AVLNode *temp = node->left;
      delete node;
      return temp;
    }
    
    // Case 2: Two children
    AVLNode *temp = findMinNode(node->right);
    
    // Copy data (preserve the node structure)
    node->student_ID = temp->student_ID;
    node->name = temp->name;
    node->courses = temp->courses;
    node->GPA = temp->GPA;
    
    // Delete the inorder successor
    node->right = deleteHelper(node->right, temp->student_ID);
  }
  
  if (node == nullptr) {
    return node;
  }
  
  // Step 2: Update height
  node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
  
  // Step 3: Get balance factor
  int balance = getBalance(node);
  
  // Step 4: Rebalance (4 cases)
  
  // Left-Left Case
  if (balance > 1 && getBalance(node->left) >= 0) {
    return rotateRight(node);
  }
  
  // Left-Right Case
  if (balance > 1 && getBalance(node->left) < 0) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  }
  
  // Right-Right Case
  if (balance < -1 && getBalance(node->right) <= 0) {
    return rotateLeft(node);
  }
  
  // Right-Left Case
  if (balance < -1 && getBalance(node->right) > 0) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }
  
  return node;
}

// ==================== DISPLAY OPERATION ====================

void AVLTree::display() {
  if (isEmpty()) {
    std::cout << "\n✗ No student records found.\n";
    return;
  }
  
  std::cout << "\n";
  std::cout << std::string(80, '=') << std::endl;
  std::cout << "STUDENT GRADE RECORDS (Sorted by Student ID)\n";
  std::cout << std::string(80, '=') << std::endl;
  
  inorderTraversal(root);
  
  std::cout << std::string(80, '=') << std::endl;
}

/**
 * INORDER TRAVERSAL
 * PSEUDOCODE:
 * 1. Visit left subtree
 * 2. Process current node (display)
 * 3. Visit right subtree
 * Result: Sorted order by Student ID
 */
void AVLTree::inorderTraversal(AVLNode *node) {
  if (node != nullptr) {
    inorderTraversal(node->left);
    
    // Display node data
    std::cout << "\nID: " << node->getStudentID()
              << " | Name: " << node->getName()
              << " | GPA: " << std::fixed << std::setprecision(2)
              << node->getGPA() << std::endl;
    
    std::cout << "Courses (" << node->getCourseCount() << "):\n";
    for (const auto &course : node->getCourses()) {
      std::cout << "  - " << course.courseName << ": "
                << std::fixed << std::setprecision(2)
                << course.grade << std::endl;
    }
    std::cout << std::string(80, '-') << std::endl;
    
    inorderTraversal(node->right);
  }
}

// ==================== FILE I/O ====================

void AVLTree::saveToFile(const std::string &filename) {
  std::ofstream file(filename);
  
  if (!file.is_open()) {
    std::cout << "\n✗ Error: Could not create file '" << filename << "'\n";
    return;
  }
  
  file << "StudentID,Name,Course,Grade,GPA\n";
  saveToFileHelper(root, file);
  
  file.close();
  std::cout << "\n✓ Data saved successfully to '" << filename << "'!\n";
}

void AVLTree::saveToFileHelper(AVLNode *node, std::ofstream &file) {
  if (node != nullptr) {
    saveToFileHelper(node->left, file);
    
    // Save each course as a separate line
    for (const auto &course : node->getCourses()) {
      file << node->getStudentID() << ","
           << node->getName() << ","
           << course.courseName << ","
           << std::fixed << std::setprecision(2) << course.grade << ","
           << std::fixed << std::setprecision(2) << node->getGPA() << "\n";
    }
    
    saveToFileHelper(node->right, file);
  }
}

/**
 * LOAD FROM FILE
 * PSEUDOCODE:
 * 1. Open file
 * 2. Skip header line
 * 3. For each line:
 *    - Parse: StudentID, Name, Course, Grade, GPA
 *    - Insert into AVL tree (auto-balances)
 * 4. Close file
 */
void AVLTree::loadFromFile(const std::string &filename) {
  std::ifstream file(filename);
  
  if (!file.is_open()) {
    std::cout << "\n✗ Error: Could not open file '" << filename << "'\n";
    return;
  }
  
  std::string line;
  getline(file, line); // Skip header
  
  int count = 0;
  while (getline(file, line)) {
    std::stringstream ss(line);
    std::string idStr, name, course, gradeStr, gpaStr;
    
    getline(ss, idStr, ',');
    getline(ss, name, ',');
    getline(ss, course, ',');
    getline(ss, gradeStr, ',');
    getline(ss, gpaStr, ',');
    
    try {
      int id = std::stoi(idStr);
      float grade = std::stof(gradeStr);
      insert(id, name, course, grade);
      count++;
    } catch (...) {
      std::cout << "Warning: Skipped invalid line\n";
    }
  }
  
  file.close();
  std::cout << "\n✓ Data loaded successfully from '" << filename << "'!\n";
  std::cout << "Total records loaded: " << count << " course entries\n";
}

