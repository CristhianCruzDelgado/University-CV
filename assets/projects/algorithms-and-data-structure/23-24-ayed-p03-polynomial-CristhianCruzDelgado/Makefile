CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_polynomial
SOURCES = main_polynomial.cc

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
