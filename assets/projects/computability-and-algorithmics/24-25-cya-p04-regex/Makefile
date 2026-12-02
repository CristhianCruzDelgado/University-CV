# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Subject: Computability and Algorithmics
# Year: 2nd
# Lab 4: regex
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 29/09/2024
# File p04_code_analyzer.cc: build file


CC = g++
CFLAGS = -I
TARGET = p04_code_analyzer
SRC = src/p04_code_analyzer.cc src/tools.cc src/MyException.cc src/scheme.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)