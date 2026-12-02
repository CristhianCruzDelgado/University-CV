# Advanced Algorithms and Data Structures 2024-2025
# Year: 2nd
# Lab 4: hash search
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 25/3/2025
# File Makefile: build rules.

CC = g++
CFLAGS = -I
TARGET = scatter_search
SRC = src/scatter_search_main.cc src/tools.h src/ScatterSearchException.h src/Sequence.h src/staticSequence.h src/dynamicSequence.h src/HashTable.h src/DispersionFunction.h src/ExplorationFunction.h src/nif.h

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)