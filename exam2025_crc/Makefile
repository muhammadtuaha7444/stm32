# Exam 2025: CRC-32, hardware unit of the STM32F1 vs software
#   make test     Q6-Q8: software CRC on the PC, compared with the crccalc.com values
#   make          STM32: crc_qemu.bin (QEMU) and crc.bin (board)
#   make qemu     run in QEMU (software CRC + timing; the CRC unit is not emulated)
#   make flash    STM32F103 board (stm32flash, BOOT0=1 + reset), then make term
#   make clean

LIB   = $(HOME)/Microcontrollers/Firmware/libs/libopencm3
CC    = arm-none-eabi-gcc
CFLAGS  = -Wall -g -mthumb -mcpu=cortex-m3 -msoft-float -DSTM32F1 -Os -I$(LIB)/include -I..
LDFLAGS = --static -nostartfiles -T../stm32f1.ld -L$(LIB)/lib --specs=nano.specs --specs=nosys.specs
LDLIBS  = -lopencm3_stm32f1
SRCS  = main_stm32.c crc_soft.c ../uart_f1.c

all: crc_qemu.bin crc.bin

test: test_pc.c crc_soft.c crc_soft.h
	gcc -Wall -O2 -o test_pc test_pc.c crc_soft.c
	./test_pc

crc_qemu.elf: $(SRCS) crc_soft.h
	$(CC) $(CFLAGS) -DQEMU -o $@ $(SRCS) $(LDFLAGS) $(LDLIBS)
crc.elf: $(SRCS) crc_soft.h
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS) $(LDLIBS)
%.bin: %.elf
	arm-none-eabi-objcopy -Obinary $< $@

qemu: crc_qemu.bin
	qemu-system-arm -M stm32vldiscovery -nographic -monitor none -serial stdio \
	  -icount shift=0 -semihosting-config enable=on,target=native -kernel crc_qemu.bin

flash: crc.bin
	stm32flash -w crc.bin -v -g 0x0 /dev/ttyUSB0
term:
	minicom -D /dev/ttyUSB0 -b 115200

clean:
	rm -f *.elf *.bin test_pc

.PHONY: all test qemu flash term clean
