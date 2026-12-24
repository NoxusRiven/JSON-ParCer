
CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra

all: bin/test

run: bin/test
	./bin/test

bin/test: test-json.cpp ../src/JSON_Parcer.cpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f bin/test

.PHONY: all run clean