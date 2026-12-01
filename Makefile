CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Isrc

RAYLIB_CFLAGS ?= $(shell pkg-config --cflags raylib 2>/dev/null)
RAYLIB_LIBS   ?= $(shell pkg-config --libs raylib 2>/dev/null)

# game logic, shared by both executables
CORE := $(wildcard src/*.cpp)
HDRS := $(wildcard src/*.h) $(wildcard app/*.h)

GUI_SRCS := app/gui.cpp app/ui.cpp app/faces.cpp app/sound.cpp
CLI_SRCS := app/console.cpp
TEST_SRCS := test/test.cpp

all: rayjack rayjack-cli

# raylib version
rayjack: $(CORE) $(GUI_SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(RAYLIB_CFLAGS) $(CORE) $(GUI_SRCS) -o $@ $(RAYLIB_LIBS)

# console version (no raylib)
rayjack-cli: $(CORE) $(CLI_SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(CORE) $(CLI_SRCS) -o $@

# tests of the game logic
rayjack-test: $(CORE) $(TEST_SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(CORE) $(TEST_SRCS) -o $@

test: rayjack-test
	./rayjack-test

run: rayjack
	./rayjack

run-cli: rayjack-cli
	./rayjack-cli

PREFIX ?= /usr/local

install: rayjack rayjack-cli
	install -Dm755 rayjack $(DESTDIR)$(PREFIX)/bin/rayjack
	install -Dm755 rayjack-cli $(DESTDIR)$(PREFIX)/bin/rayjack-cli
	install -Dm644 assets/card.ttf $(DESTDIR)$(PREFIX)/share/rayjack/card.ttf
	install -Dm644 assets/icon.png $(DESTDIR)$(PREFIX)/share/rayjack/icon.png
	install -Dm644 assets/OFL.txt $(DESTDIR)$(PREFIX)/share/rayjack/OFL.txt
	install -Dm644 assets/rayjack.desktop $(DESTDIR)$(PREFIX)/share/applications/rayjack.desktop
	install -Dm644 assets/icon.png $(DESTDIR)$(PREFIX)/share/icons/hicolor/256x256/apps/rayjack.png

# web version: needs Emscripten (em++); the result in build/web is a static site
RAYLIB_WEB ?= build/raylib-web
WEB_FLAGS := -sUSE_GLFW=3 -sASYNCIFY -sALLOW_MEMORY_GROWTH=1 \
             --preload-file assets/card.ttf@/assets/card.ttf --shell-file app/web.html

# raylib 5.5 compiled for the web, the first time only
$(RAYLIB_WEB)/src/libraylib.a:
	git clone --depth 1 --branch 5.5 https://github.com/raysan5/raylib $(RAYLIB_WEB)
	$(MAKE) -C $(RAYLIB_WEB)/src PLATFORM=PLATFORM_WEB

web: $(CORE) $(GUI_SRCS) $(HDRS) app/web.html $(RAYLIB_WEB)/src/libraylib.a
	mkdir -p build/web
	em++ -std=c++17 -Os -Wall -Wextra -Isrc -I$(RAYLIB_WEB)/src $(CORE) $(GUI_SRCS) \
		$(RAYLIB_WEB)/src/libraylib.a $(WEB_FLAGS) -o build/web/index.html
	cp assets/icon.png build/web/icon.png

clean:
	rm -f rayjack rayjack-cli rayjack-test
	rm -rf build/web

.PHONY: all test run run-cli install web clean
