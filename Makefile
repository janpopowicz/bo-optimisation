CXX ?= g++
CXXFLAGS ?= -O3 -std=c++17 -Wall -Wextra -Wpedantic

.PHONY: all run test clean
all: build/bo
build/bo: src/main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@
run: build/bo
	./build/bo
test: build/bo
	./build/bo --test
clean:
	rm -rf build results
