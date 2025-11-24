/**
 * AVLTree.h
 * Student Grade Monitoring System
 * CSC 307 - Data Structures and Algorithm Analysis, Fall 2025
 * 
 * AVL Tree - Self-balancing binary search tree
 * Guarantees O(log n) time for insert, search, update, delete
 */

#ifndef AVLTREE_H
#define AVLTREE_H

#include "AVLNode.h"
#include <string>

class AVLTree {
private:
  AVLNode *root;
  
  // Helper functions
  int getHeight(AVLNode *node);
  int getBalance(AVLNode *node);
  AVLNode *rotateLeft(AVLNode *node);
  AVLNode *rotateRight(AVLNode *node);
  AVLNode *findMinNode(AVLNode *node);
  
  // Recursive helpers
  AVLNode *insertHelper(AVLNode *node, int student_ID, 
                        const std::string &name,
                        const std::string &course, float grade);
  AVLNode *deleteHelper(AVLNode *node, int student_ID);
  AVLNode *searchHelper(AVLNode *node, int student_ID);
  void inorderTraversal(AVLNode *node);
  void saveToFileHelper(AVLNode *node, std::ofstream &file);
  void destroyTree(AVLNode *node);

public:
  AVLTree();
  ~AVLTree();
  
  // Main operations
  void insert(int student_ID, const std::string &name,
              const std::string &course, float grade);
  AVLNode *search(int student_ID);
  bool updateCourse(int student_ID, const std::string &courseName,
                    float newGrade);
  bool deleteCourse(int student_ID, const std::string &courseName);
  void deleteStudent(int student_ID);
  void display();
  void saveToFile(const std::string &filename);
  void loadFromFile(const std::string &filename);
  bool isEmpty() const;
};

#endif // AVLTREE_H

