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
