CXX = g++
CXXFLAGS = -std=c++17 -Wall

TARGETS = conditional-inference conditional-inference-modified

all: $(TARGETS)

%: src/%.cc
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS)

.PHONY: all clean
