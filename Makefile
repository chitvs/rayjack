CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra $(shell pkg-config --cflags raylib)
LDLIBS   := $(shell pkg-config --libs raylib)

bj: src/main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)

run: bj
	./bj

clean:
	rm -f bj

.PHONY: run clean
