CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task7

task7: main.cpp lru_runner.cpp tests.cpp interactive.cpp lru_runner.hpp tests.hpp interactive.hpp data_structures/LRUCache.hpp data_structures/DoublyLinkedList.hpp
	$(CXX) $(CXXFLAGS) main.cpp lru_runner.cpp tests.cpp interactive.cpp -o task7

clean:
	rm -f task7 task7.exe
