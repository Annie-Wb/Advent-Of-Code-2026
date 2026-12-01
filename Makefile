CXX      ?= g++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -g

# make 1          -> builds day1.cpp into build/day1
# make run DAY=1  -> builds and runs build/day1
%: day%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o build/day$@

run: build/day$(DAY)
	./build/day$(DAY) $(if $(INPUT),$(INPUT))

build/day$(DAY): day$(DAY).cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

.PHONY: run clean
clean:
	rm -rf build
