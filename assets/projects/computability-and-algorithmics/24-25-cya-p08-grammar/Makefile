# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Subject: Computability and Algorithmics
# Year: 2nd
# Lab 8: grammar to CNF
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 30/10/2024
# File Makefile: build file


CC = g++
CFLAGS = -I
TARGET = p08_grammar_to_CNF
SRC = src/p08_grammar_to_CNF.cc src/tools.cc src/MyException.cc src/symbol.cc src/alphabet.cc src/string.cc src/grammar.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)