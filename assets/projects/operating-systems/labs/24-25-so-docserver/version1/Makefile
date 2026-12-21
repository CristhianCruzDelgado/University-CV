TARGET = docserver
SRC = docserver.o manipulator.o safe_map.o tools.o 

CXXFLAGS = -std=c++23 -Wall -Wextra -Werror -Wpedantic \
           -Wshadow -Wnon-virtual-dtor -Wold-style-cast \
           -Wcast-align -Wunused -Woverloaded-virtual \
           -Wconversion -Wsign-conversion -Wnull-dereference \
           -Wdouble-promotion -Wformat=2 -Wmisleading-indentation \
           -Wduplicated-cond -Wduplicated-branches -Wlogical-op \
           -Wuseless-cast -fsanitize=address,undefined,leak

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

.PHONY: all clean

clean:
	rm -f $(SRC) $(TARGET) *.o

rebuild: clean all
