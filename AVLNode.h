/**
 * AVLNode.h
 * Student Grade Monitoring System
 * CSC 307 - Data Structures and Algorithm Analysis, Fall 2025
 * 
 * AVL Tree Node - Self-balancing binary search tree node
 */

#ifndef AVLNODE_H
#define AVLNODE_H

#include <string>
#include <vector>

// Course record structure
struct CourseRecord {
  std::string courseName;
  float grade;
  
  CourseRecord(const std::string &name, float g) 
    : courseName(name), grade(g) {}
};

class AVLNode {
private:
  int student_ID;
  std::string name;
  std::vector<CourseRecord> courses;
  float GPA;
  int height;
  AVLNode *left;
  AVLNode *right;
  
  void calculateGPA();

public:
  // Constructor
  AVLNode(int id, const std::string &n, const std::string &c, float g);
  
  // Getters
  int getStudentID() const;
  std::string getName() const;
  float getGPA() const;
  int getHeight() const;
  AVLNode *getLeft() const;
  AVLNode *getRight() const;
  const std::vector<CourseRecord> &getCourses() const;
  int getCourseCount() const;
  
  // Course operations
  void addCourse(const std::string &courseName, float grade);
  bool updateCourse(const std::string &courseName, float newGrade);
  bool deleteCourse(const std::string &courseName);
  bool hasCourse(const std::string &courseName) const;
  
  // Setters
  void setHeight(int h);
  void setLeft(AVLNode *l);
  void setRight(AVLNode *r);
  
  friend class AVLTree;
};

#endif // AVLNODE_H

