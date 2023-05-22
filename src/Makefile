CXX=g++
LD=g++
CXXFLAGS=-std=c++17 -Wall -pedantic
LIBS=
OBJS=main.o CApplication.o CCherry.o CCoin.o CCommandKeys.o CField.o CFunctionsDump.o CGame.o CGameSettings.o CGhost.o CGoStraight.o CHuntPacman.o CInterface.o CMap.o CMove.o CObjectsAppearance.o CPacMan.o CPosition.o CReadConfiguration.o CRunAway.o CStaticObject.o CTeleport.o

all: pacman

pacman: $(OBJS)
	$(LD) $(CXXFLAGS) -o $@ $^
	
%.o: %.cpp
	$(CXX) $(CXFLAGS) -c -o $@ $<

clean:
	rm -f *.o pacman ~*

deps:
	$(CXX) -MM *cpp > Makefile.d

-include Makefile.d
	
