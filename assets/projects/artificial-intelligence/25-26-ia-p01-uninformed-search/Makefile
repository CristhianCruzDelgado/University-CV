# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Subject: Artificial Intelligence
# Year: 3rd
# Lab 1: uninformed search
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 24/09/2025
# File Makefile: build file

CC = g++

TARGET = uninformed_search
SRC = src/main_uninformed_search.cc src/tools.cc src/node.cc src/matrix.cc src/MyException.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)