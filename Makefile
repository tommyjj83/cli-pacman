CXX=g++
LD=g++
CXXFLAGS=-std=c++17 -Wall -pedantic
HDRS=$(wildcard src/*.h)
SRCS=$(wildcard src/*.cpp)
OBJS=$(SRCS:src/%.cpp=src/%.o)

.PHONY: all
all: compile doc

.PHONY: run
run: compile
	./jarosto4

.PHONY: compile
compile: jarosto4

jarosto4: $(OBJS)
	$(LD) $(CXXFLAGS) -o $@ $^
	
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
	
doc: Doxyfile $(HDRS)
	doxygen Doxyfile

.PHONY: clean
clean:
	rm -f src/*.o jarosto4 *.conf scoreboard
	rm -rf doc/

deps:
	$(CXX) -MM src/*.cpp > Makefile.d

-include Makefile.d
