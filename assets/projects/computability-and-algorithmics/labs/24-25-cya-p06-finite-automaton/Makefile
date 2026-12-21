# Escuela Superior de Ingeniería y Tecnología
# Bachelor's Degree in Computer Engineering
# Subject: Computability and Algorithmics
# Year: 2nd
# Lab 6: finite automaton
# Author: Cristhian Adoney Cruz Delgado
# Email: alu0101648293@ull.edu.es
# Date: 16/10/2024
# File p06_finite_automaton_simulator.cc: build file


CC = g++
CFLAGS = -I
TARGET = p06_finite_automaton_simulator
SRC = src/p06_finite_automaton_simulator.cc src/tools.cc src/MyException.cc src/symbol.cc src/alphabet.cc src/string.cc src/finite_automaton.cc

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)