CXX = g++
CXXFLAGS = -O2 -std=c++17 -Iinclude

# Some macOS Command Line Tools installs keep libc++ headers in a versioned
# SDK instead of the generic include path. Add that SDK only when available.
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
DEVELOPER_DIR := $(shell xcode-select -p 2>/dev/null)
SDK_PATH := $(shell for sdk in "$(DEVELOPER_DIR)"/SDKs/MacOSX*.sdk; do [ -f "$$sdk/usr/include/c++/v1/vector" ] && echo "$$sdk"; done | tail -n 1)
ifneq ($(strip $(SDK_PATH)),)
CXXFLAGS += -isysroot $(SDK_PATH) -isystem $(SDK_PATH)/usr/include/c++/v1
endif
endif

ALGOS = src/naive.cpp src/prefix_doubling.cpp src/dc3.cpp src/sais.cpp
HEADERS = include/sa.h include/io.h

.PHONY: all clean inputs test benchmark plots experiments

all: build/sa_run build/sa_check

build/sa_run: tools/run.cpp src/io.cpp $(ALGOS) $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ tools/run.cpp src/io.cpp $(ALGOS)

build/sa_check: tools/check.cpp src/io.cpp $(HEADERS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ tools/check.cpp src/io.cpp

clean:
	rm -rf build out

# ---------------------------------------------------------------------------
# Shortcuts for the experiment workflow (see GUIDE.md).
#   make inputs       create all input texts in data/
#   make test         build, then check every algorithm is correct
#   make benchmark    build, then time all algorithms -> results/results.csv
#   make plots        draw graphs from results.csv -> plots/
#   make experiments  do everything above, in order (stops if a test fails)
# ---------------------------------------------------------------------------
inputs:
	python3 scripts/generate_inputs.py

test: all
	bash scripts/test_all.sh

benchmark: all
	python3 scripts/benchmark.py

plots:
	python3 scripts/plot.py

experiments: all
	python3 scripts/generate_inputs.py
	bash scripts/test_all.sh
	python3 scripts/benchmark.py
	python3 scripts/plot.py
