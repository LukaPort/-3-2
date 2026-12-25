.PHONY: all
all: lab3.exe
lab3.exe: main.o stack.o sort.o fileio.o benchmark.o
	gcc -o lab3.exe main.o stack.o sort.o fileio.o benchmark.o

main.o: main.c
	gcc -c main.c -o main.o

stack.o: stack.c
	gcc -c stack.c -o stack.o

sort.o: sort.c
	gcc -c sort.c -o sort.o

fileio.o: fileio.c
	gcc -c fileio.c -o fileio.o

benchmark.o: benchmark.c
	gcc -c benchmark.c -o benchmark.o

