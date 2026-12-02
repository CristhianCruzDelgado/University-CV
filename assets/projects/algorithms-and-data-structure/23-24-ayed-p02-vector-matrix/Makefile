CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_p2
SOURCES = src/main_p2.cpp src/rational_t.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
