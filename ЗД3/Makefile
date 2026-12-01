CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

all: task3

task3: main.cpp set_ops.cpp tests.cpp interactive.cpp set_ops.hpp tests.hpp interactive.hpp data_structures/HashSet.hpp data_structures/OneLinkedList.hpp
	$(CXX) $(CXXFLAGS) main.cpp set_ops.cpp tests.cpp interactive.cpp -o task3

clean:
	rm -f task3 task3.exe
