# Advanced Algorithms and Data Structures 2024-2025
# Year: 2nd
# Lab 2: positional notation for big numbers
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 18/2/2025
# File Makefile: build rules.

CC = g++
CFLAGS = -I
TARGET = big_nums
SRC = big_number_main.cc BigUnsigned.h BigInteger.h BigRational.h BigNumber.h BigNumberException.h

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)