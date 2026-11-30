CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra $(shell pkg-config --cflags raylib)
LDLIBS   := $(shell pkg-config --libs raylib)

SRCS := $(wildcard src/*.cpp)
HDRS := $(wildcard src/*.h)

bj: $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@ $(LDLIBS)

run: bj
	./bj

clean:
	rm -f bj

.PHONY: run clean
