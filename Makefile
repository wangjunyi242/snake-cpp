CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Wpedantic

GAME_OBJECTS = build/snake.o build/board.o build/game.o
APP_OBJECTS = build/main.o build/terminal.o $(GAME_OBJECTS)
TEST_OBJECTS = build/game_tests.o $(GAME_OBJECTS)

.PHONY: all run test clean

all: build/snake

run: build/snake
	./build/snake

test: build/game_tests
	./build/game_tests

build/snake: $(APP_OBJECTS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/game_tests: $(TEST_OBJECTS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build/game_tests.o: tests/game_tests.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -MMD -MP -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build

-include $(APP_OBJECTS:.o=.d) build/game_tests.d
