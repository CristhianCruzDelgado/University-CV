# Advanced Algorithms and Data Structures 2024-2025
# Year: 2nd
# Lab 6: trees (ADT)
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 29/4/2025
# File Makefile: build rules.

CC = g++
CFLAGS = -I
TARGET = tree
SRC = src/tree_main.cc src/tools.h src/TreeException.h src/nif.h src/NodeB.h src/NodeVL.h src/AB.h src/ABB.h src/AVL.h

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)