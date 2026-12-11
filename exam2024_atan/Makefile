# Exam 2024: arctangent in fixed point (polynomial fit and Lyons)
#   make fit          Q5/Q13: errors of Lyons and of polynomial fits (Octave)
#   make test         Q6/Q7: PC check, x = 0..1 step 0.1
#   make              Q8: STM32 build atan_qemu.bin (QEMU) and atan.bin (board)
#   make qemu         Q9: run in QEMU, time per call in instructions
#   make NEWLIB=1 ... same with newlib's atan() (Q10/Q11)
#   make size         Q10: code size without / with newlib's atan
#   make gdb-atan     Q12: which function runs when atan() is called (QEMU + gdb)
#   make flash        STM32F100 discovery: st-flash   (flash103: STM32F103 + stm32flash)
#   make clean

LIB   = $(HOME)/Microcontrollers/Firmware/libs/libopencm3
CC    = arm-none-eabi-gcc
CFLAGS  = -Wall -g -mthumb -mcpu=cortex-m3 -msoft-float -DSTM32F1 -Os -I$(LIB)/include -I..
LDFLAGS = --static -nostartfiles -T../stm32f1.ld -L$(LIB)/lib --specs=nano.specs --specs=nosys.specs
LDLIBS  = -lopencm3_stm32f1 -lm
SRCS  = main_stm32.c atan_fixed.c fixed.c ../uart_f1.c
ifdef NEWLIB
CFLAGS += -DNEWLIB
endif
QEMU_RUN = qemu-system-arm -M stm32vldiscovery -nographic -monitor none -serial stdio \
           -icount shift=0 -semihosting-config enable=on,target=native

all: atan_qemu.bin atan.bin

fit:
	octave --no-gui -q fit.m

test: test_pc.c atan_fixed.c fixed.c
	gcc -Wall -O2 -o test_pc test_pc.c atan_fixed.c fixed.c -lm
	./test_pc

atan_qemu.elf: $(SRCS) FORCE
	$(CC) $(CFLAGS) -DQEMU -o $@ $(SRCS) $(LDFLAGS) $(LDLIBS)
atan.elf: $(SRCS) FORCE
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS) $(LDLIBS)
%.bin: %.elf
	arm-none-eabi-objcopy -Obinary $< $@

qemu: atan_qemu.bin
	$(QEMU_RUN) -kernel atan_qemu.bin

size:
	@$(MAKE) -s -B atan.bin; arm-none-eabi-size atan.elf | tail -1 | awk '{print "without newlib atan: text =", $$1, "bytes"}'
	@$(MAKE) -s -B atan.bin NEWLIB=1; arm-none-eabi-size atan.elf | tail -1 | awk '{print "with    newlib atan: text =", $$1, "bytes"}'

gdb-atan:
	@$(MAKE) -s -B atan_qemu.bin NEWLIB=1
	$(QEMU_RUN) -kernel atan_qemu.bin -S -s > /dev/null 2>&1 & \
	gdb-multiarch -q -batch -x gdb_atan.cmd atan_qemu.elf 2>&1 | grep -v "No such file\|Kill the program"; true

flash: atan.bin
	st-flash write atan.bin 0x8000000
flash103: atan.bin
	stm32flash -w atan.bin -v -g 0x0 /dev/ttyUSB0

clean:
	rm -f *.elf *.bin test_pc

FORCE:
.PHONY: all fit test qemu size gdb-atan flash flash103 clean FORCE
