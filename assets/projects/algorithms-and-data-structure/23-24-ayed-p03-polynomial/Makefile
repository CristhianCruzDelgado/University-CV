CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_polynomial
SOURCES = src/main_polynomial.cc

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
