CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -O2 -Isrc

.PHONY: all test clean

all: match3

match3: src/main.cpp src/match3.cpp src/match3.hpp
	$(CXX) $(CXXFLAGS) src/main.cpp src/match3.cpp -o match3

match3_tests: tests/test_match3.cpp src/match3.cpp src/match3.hpp
	$(CXX) $(CXXFLAGS) tests/test_match3.cpp src/match3.cpp -o match3_tests

test: match3_tests
	./match3_tests

clean:
	rm -f match3 match3_tests
