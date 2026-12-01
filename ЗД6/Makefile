CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task6

task6: main.cpp analysis.cpp isomorphic.cpp tests.cpp interactive.cpp analysis.hpp isomorphic.hpp tests.hpp interactive.hpp data_structures/HashTable.hpp data_structures/Array.hpp
	$(CXX) $(CXXFLAGS) main.cpp analysis.cpp isomorphic.cpp tests.cpp interactive.cpp -o task6

clean:
	rm -f task6 task6.exe
