# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Subject: Computability and Algorithmics
# Year: 2nd
# Lab 2: strings
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 19/09/2024
# File p02_strings.cc: build file


CC = g++
CFLAGS = -I
TARGET = p02_strings
SRC = src/p02_strings.cc src/tools.cc src/MyException.cc src/symbol.cc src/alphabet.cc src/string.cc src/language.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)