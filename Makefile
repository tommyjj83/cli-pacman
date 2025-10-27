CXX=g++
LD=g++
CXXFLAGS=-std=c++20 -O2 -Wall -pedantic
HDRS=$(wildcard src/*.h)
SRCS=$(wildcard src/*.cpp)
OBJS=$(SRCS:src/%.cpp=src/%.o)
TARGET=pacman

.PHONY: all
all: compile doc

.PHONY: run
run: compile
	./$(TARGET)

.PHONY: compile
compile: $(TARGET)

$(TARGET): $(OBJS)
	$(LD) $(CXXFLAGS) -o $@ $^
	
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
	
doc: Doxyfile $(HDRS)
	doxygen Doxyfile

.PHONY: clean
clean:
	rm -f src/*.o $(TARGET) *.conf scoreboard
	rm -rf doc/

deps:
	$(CXX) -MM src/*.cpp > Makefile.d

-include Makefile.d
