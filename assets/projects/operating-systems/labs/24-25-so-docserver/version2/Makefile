TARGET = docserver
SRC = docserver.o tools.o safe_fd.o safe_map.o 

CXXFLAGS = -std=c++23 -Wall -Wextra -Werror -Wpedantic \
           -Wshadow -Wnon-virtual-dtor -Wold-style-cast \
           -Wcast-align -Wunused -Woverloaded-virtual \
           -Wconversion -Wsign-conversion -Wnull-dereference \
           -Wdouble-promotion -Wformat=2 -Wmisleading-indentation \
           -Wduplicated-cond -Wduplicated-branches -Wlogical-op \
           -Wuseless-cast

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

.PHONY: all clean

clean:
	rm -f $(SRC) $(TARGET) *.o

rebuild: clean all
