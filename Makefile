CXX ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra -Wpedantic
LDFLAGS ?=
TOOLS := build/sets build/logic build/mst

.PHONY: all test clean
all: $(TOOLS)
build:
	mkdir -p build
build/%: src/%.cpp | build
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) -o $@
test: all
	python3 tests/smoke.py build
clean:
	rm -f $(TOOLS)
