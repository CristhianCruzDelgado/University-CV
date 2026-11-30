# Advanced Algorithms and Data Structures 2024-2025
# Year: 2nd
# Lab 1: big number representation
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 4/2/2025
# File Makefile: build rules.

CC = g++
CFLAGS = -I
TARGET = big_nums
SRC = big_nums_main.cc BigUnsigned.cc BigInteger.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)