CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task2

task2: main.cpp set_db.cpp tests.cpp interactive.cpp set_db.hpp tests.hpp interactive.hpp data_structures/HashSet.hpp data_structures/OneLinkedList.hpp
	$(CXX) $(CXXFLAGS) main.cpp set_db.cpp tests.cpp interactive.cpp -o task2

clean:
	rm -f task2 task2.exe
