CXX=g++
LD=g++
CXXFLAGS=-std=c++17 -Wall -pedantic -g
LIBS=
SRCS=$(wildcard *.cpp)
OBJS=$(SRCS:.cpp=.o)

all: pacman

pacman: $(OBJS)
	$(LD) $(CXXFLAGS) -o $@ $^
	
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f *.o pacman ~*
	
run: pacman
	valgrind --track-origins=yes ./pacman
