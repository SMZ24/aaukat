# Makefile for Student Grade Monitoring System (AVL Tree)

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = GradeSystem
SOURCES = main.cpp AVLNode.cpp AVLTree.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

rebuild: clean all

.PHONY: all run clean rebuild
