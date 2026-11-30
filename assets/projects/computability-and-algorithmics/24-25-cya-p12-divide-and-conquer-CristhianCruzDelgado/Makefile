# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Subject: Computability and Algorithmics
# Year: 2nd
# Lab 12: divide and conquer
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 11/12/2024
# File Makefile: build file


CC = g++
CFLAGS = -I
TARGET = p12_divide_conquer
SRC = p12_divide_conquer.cc point_types.cc point_set.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)