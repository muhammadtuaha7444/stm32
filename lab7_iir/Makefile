# Lab 7 part 2: IIR filter (professor's slides 15-20), same structure as lab7_fir
#   make        compile lfsr.c -> lfsr
#   make run    generate the signal -> lfsr.txt
#   make iir    design the IIR (Octave) -> iir_coefs.h, compile iir.c, filter lfsr.txt -> iir_filtered.txt
#   make check  compare iir.c with Octave filter() and plot FIR/IIR spectra -> fig_fir_iir.png
#   make clean  remove the programs and the outputs

CC     = gcc
CFLAGS = -Wall

all: lfsr

lfsr: lfsr.c
	$(CC) $(CFLAGS) -o lfsr lfsr.c

run: lfsr
	./lfsr > lfsr.txt
	@echo "number of values: `wc -l < lfsr.txt`"

iir_coefs.h: iir_design.m
	octave --no-gui -q iir_design.m

iir: iir.c iir_coefs.h
	$(CC) $(CFLAGS) -o iir iir.c
	./iir

check: iir
	octave --no-gui -q iir_check.m

clean:
	rm -f lfsr lfsr.txt iir iir_filtered.txt fig_fir_iir.png

.PHONY: all run iir check clean
