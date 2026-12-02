CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main
SOURCES = src/main.cpp src/graph.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
