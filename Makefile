CXX = g++
PYTHON ?= python3
CXXFLAGS = -std=c++17 -Wall -Wextra
OBJ = src/blocks.o src/board.o src/game.o src/input.o src/render.o src/sound.o

tetris: $(OBJ) src/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: tests/test_tetris
	./tests/test_tetris

test-launcher: tetris
	$(PYTHON) tests/test_launcher.py

tests/test_tetris: $(OBJ) tests/test_tetris.o
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp src/*.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o tests/*.o tests/test_tetris tetris

.PHONY: test test-launcher clean
