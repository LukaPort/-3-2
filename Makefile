all: lab3.exe

.PHONY: all

lab3.exe: main.o stack.o sort.o fileio.o
	gcc -o lab3.exe main.o stack.o sort.o fileio.o

main.o: main.c fileio.h sort.h stack.h
	gcc -c main.c -o main.o

stack.o: stack.c stack.h
	gcc -c stack.c -o stack.o

sort.o: sort.c sort.h stack.h
	gcc -c sort.c -o sort.o

fileio.o: fileio.c fileio.h stack.h
	gcc -c fileio.c -o fileio.o
