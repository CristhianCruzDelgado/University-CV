CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_sllpolynomial
SOURCES = src/main_sllpolynomial.cc

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
