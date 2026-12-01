CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task1

task1: main.cpp scheduler.cpp tests.cpp interactive.cpp scheduler.hpp tests.hpp interactive.hpp data_structures/Stack.hpp
	$(CXX) $(CXXFLAGS) main.cpp scheduler.cpp tests.cpp interactive.cpp -o task1

clean:
	rm -f task1 task1.exe
