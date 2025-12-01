CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

all: lab13

lab13: lab13.o
	$(CXX) $(CXXFLAGS) -o lab13 lab13.o

lab13.o: lab13.cpp
	$(CXX) $(CXXFLAGS) -c lab13.cpp

clean:
	rm -f lab13 lab13.o
