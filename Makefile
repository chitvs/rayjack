CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Isrc

RAYLIB_CFLAGS := $(shell pkg-config --cflags raylib)
RAYLIB_LIBS   := $(shell pkg-config --libs raylib)

# game logic, shared by both executables
CORE := $(wildcard src/*.cpp)
HDRS := $(wildcard src/*.h) $(wildcard app/*.h)

GUI_SRCS := app/gui.cpp app/ui.cpp
CLI_SRCS := app/console.cpp

all: bj bj-cli

# raylib version
bj: $(CORE) $(GUI_SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(RAYLIB_CFLAGS) $(CORE) $(GUI_SRCS) -o $@ $(RAYLIB_LIBS)

# console version (no raylib)
bj-cli: $(CORE) $(CLI_SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(CORE) $(CLI_SRCS) -o $@

run: bj
	./bj

run-cli: bj-cli
	./bj-cli

clean:
	rm -f bj bj-cli

.PHONY: all run run-cli clean