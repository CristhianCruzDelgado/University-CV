CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_maze_t
SOURCES = src/main_maze_t.cpp src/maze_t.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
