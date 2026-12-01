CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task4

task4: main.cpp matcher.cpp tests.cpp interactive.cpp matcher.hpp tests.hpp interactive.hpp data_structures/Array.hpp
	$(CXX) $(CXXFLAGS) main.cpp matcher.cpp tests.cpp interactive.cpp -o task4

clean:
	rm -f task4 task4.exe
