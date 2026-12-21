# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Asignatura: Inteligencia Artifical
# Year: 3rd
# Lab 2: informed search
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 08/10/2025
# File Makefile: build file


CC = g++

TARGET = informed_search
SRC = src/main.cc src/tools.cc src/matrix.cc src/position.cc src/MyException.cc src/node.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)