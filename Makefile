CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall

all: code

code: pacman.cpp
	$(CXX) $(CXXFLAGS) -o code pacman.cpp

clean:
	rm -f code
