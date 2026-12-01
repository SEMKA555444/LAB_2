CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task5

task5: main.cpp bst.cpp tests.cpp interactive.cpp bst.hpp tests.hpp interactive.hpp data_structures/CompleteBinaryTree.hpp
	$(CXX) $(CXXFLAGS) main.cpp bst.cpp tests.cpp interactive.cpp -o task5

clean:
	rm -f task5 task5.exe
