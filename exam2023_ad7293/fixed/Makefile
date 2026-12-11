CFLAGS = -Wall

all: f

f: function1.o function2.o
	gcc -o f function1.o function2.o

function1.o: function1.c function2.h
	gcc $(CFLAGS) -c function1.c

function2.o: function2.c function2.h
	gcc $(CFLAGS) -c function2.c

clean:                     # Q13: back to a clean directory
	rm -f *.o f

.PHONY: all clean
