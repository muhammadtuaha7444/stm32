# Exam 2023: AD7293 calculations (Q1-Q8) + the given program (Q9-Q13)
#   make test     PC check of the integer formulas of Q2-Q8
#   make spi      compile the STM32 SPI driver (Q5-Q8, board only, no AD7293 in QEMU)
#   make given    compile and run the program of the exam (warnings + bug, Q9)
#   make fixed    compile and run the corrected program (Q10-Q12)
#   make clean    (Q13)

LIB = $(HOME)/Microcontrollers/Firmware/libs/libopencm3

test: test_pc.c ad7293.c ad7293.h
	gcc -Wall -o test_pc test_pc.c ad7293.c
	./test_pc

spi: spi_stm32.c ad7293.c ad7293.h
	arm-none-eabi-gcc -Wall -mthumb -mcpu=cortex-m3 -DSTM32F1 -Os -I$(LIB)/include -c spi_stm32.c
	arm-none-eabi-gcc -Wall -mthumb -mcpu=cortex-m3 -DSTM32F1 -Os -c ad7293.c -o ad7293_arm.o
	arm-none-eabi-size spi_stm32.o ad7293_arm.o

given:
	$(MAKE) -C given -B
	cd given && ./f

fixed:
	$(MAKE) -C fixed -B
	cd fixed && ./f

clean:
	rm -f test_pc *.o
	$(MAKE) -C given clean 2>/dev/null || rm -f given/*.o given/f
	$(MAKE) -C fixed clean

.PHONY: test spi given fixed clean
