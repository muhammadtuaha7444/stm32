# Lab 7: LFSR noise generator (professor's code, slide 27)
#   make        compile lfsr.c -> lfsr
#   make run    generate the signal -> lfsr.txt, show the first values
#   make filter compile fir.c and filter lfsr.txt -> filtered.txt
#   make clean  remove the programs and the outputs

CC     = gcc
CFLAGS = -Wall

all: lfsr

lfsr: lfsr.c
	$(CC) $(CFLAGS) -o lfsr lfsr.c

run: lfsr
	./lfsr > lfsr.txt
	@echo "first 20 values:"
	@head -20 lfsr.txt | tr '\n' ' '; echo
	@echo "number of values: `wc -l < lfsr.txt`"
	@echo "count of 0s and 1s:"
	@sort lfsr.txt | uniq -c

filter: fir.c fir_coefs.h
	$(CC) $(CFLAGS) -o fir fir.c
	./fir

clean:
	rm -f lfsr lfsr.txt fir filtered.txt
	
.PHONY: all run filter clean
