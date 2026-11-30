# Advanced Algorithms and Data Structures 2024-2025
# Year: 2nd
# Lab 5: sorting
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 8/4/2025
# File Makefile: build rules.

CC = g++
CFLAGS = -I
TARGET = sort
SRC = sort_main.cc tools.h SortException.h Sequence.h SortMethod.h SortAlgorithm.h ShowSortAlgorithm.h nif.h

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)