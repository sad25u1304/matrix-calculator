CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

main: src/matrix.cpp src/main.cpp
	$(CXX) $(CXXFLAGS) -o main src/matrix.cpp src/main.cpp

test: src/matrix.cpp src/test.cpp
	$(CXX) $(CXXFLAGS) -o test src/matrix.cpp src/test.cpp

run: main
	./main

test-run: test
	./test

memory-check: test
	valgrind --leak-check=full --show-leak-kinds=all ./test

docs:
	doxygen Doxyfile

clean:
	rm -f main test

.PHONY: run test-run memory-check docs clean
