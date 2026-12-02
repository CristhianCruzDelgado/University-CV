CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGET = main_rpn_t
SOURCES = src/main_rpn_t.cc

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: clean
