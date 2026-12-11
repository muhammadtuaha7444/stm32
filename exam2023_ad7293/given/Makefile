all: f

f: function1.o function2.o
	gcc -o f function1.o function2.o

function1.o: function1.c
	gcc -c function1.c

function2.o: function2.c
	gcc -c function2.c
clean:
	rm -f *.o f
