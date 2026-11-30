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
SRC = scatter_search_main.cc tools.h ScatterSearchException.h \
      Sequence.h staticSequence.h dynamicSequence.h HashTable.h \
      DispersionFunction.h ExplorationFunction.h \
	  nif.h

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)