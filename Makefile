CXX = g++
CXXFLAGS = -O2 -std=c++17 -Iinclude

ALGOS = src/naive.cpp src/prefix_doubling.cpp src/dc3.cpp src/sais.cpp
HEADERS = include/sa.h include/io.h

.PHONY: all clean

all: build/sa_run build/sa_check

build/sa_run: tools/run.cpp src/io.cpp $(ALGOS) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ tools/run.cpp src/io.cpp $(ALGOS)

build/sa_check: tools/check.cpp src/io.cpp $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ tools/check.cpp src/io.cpp

clean:
	rm -rf build out
