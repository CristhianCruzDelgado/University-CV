CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_rational_t
SOURCES = src/main_rational_t.cpp src/rational_t.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
