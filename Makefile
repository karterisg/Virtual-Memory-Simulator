all:	ask3

ask3:	ask3.o MemoryManager.o
	g++ -o ask3 ask3.o MemoryManager.o

ask3.o:	ask3.cpp
	g++ -c ask3.cpp

MemoryManager.o:	MemoryManager.cpp
	g++ -c MemoryManager.cpp

clean:
	rm -f ask3.o MemoryManager.o ask3

