# Lab 6 (slide 24): square / cubic root with integer and fixed point arithmetic
#
#   make test     build and run the PC validation (gcc, exhaustive checks)
#   make          build lab6_qemu.bin (QEMU) and lab6.bin (STM32F103 board)
#   make qemu     run lab6_qemu.bin in QEMU (results printed on the terminal)
#   make size     code size: fixed point vs libm float/double
#   make flash    program the STM32F103 board (serial bootloader, BOOT0=1 + reset)
#   make term     open the board UART (115200 bauds)
#   make qemu-gdb + make gdb   debug in QEMU (2 terminals)
#   make clean

LIB    = $(HOME)/Microcontrollers/Firmware/libs/libopencm3
CC     = arm-none-eabi-gcc
PORT  ?= /dev/ttyUSB0

CFLAGS  = -Wall -mthumb -mcpu=cortex-m3 -msoft-float -DSTM32F1 -Os -g
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -I$(LIB)/include -I..
LDFLAGS = --static -nostartfiles -T../stm32f1.ld -L$(LIB)/lib \
          --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections
LDLIBS  = -lopencm3_stm32f1 -lm

all: lab6_qemu.bin lab6.bin

# ---------------- PC validation ----------------
test_pc: test_pc.c roots.c roots.h
	gcc -O2 -Wall -o $@ test_pc.c roots.c -lm

test: test_pc
	./test_pc

# ---------------- STM32 firmware ---------------
lab6.elf: main_stm32.c roots.c roots.h ../uart_f1.c
	$(CC) $(CFLAGS) -o $@ main_stm32.c roots.c ../uart_f1.c $(LDFLAGS) $(LDLIBS)

lab6_qemu.elf: main_stm32.c roots.c roots.h ../uart_f1.c
	$(CC) $(CFLAGS) -DQEMU -o $@ main_stm32.c roots.c ../uart_f1.c $(LDFLAGS) $(LDLIBS)

%.bin: %.elf
	arm-none-eabi-objcopy -Obinary $< $@
	arm-none-eabi-size $<

# -icount shift=0: 1 instruction = 1 ns of virtual time -> SysTick gives
# an instruction count (Ctrl-C to quit)
qemu: lab6_qemu.bin
	qemu-system-arm -M stm32vldiscovery -nographic -monitor none \
	  -serial stdio -icount shift=0 -kernel lab6_qemu.bin

qemu-gdb: lab6_qemu.bin
	qemu-system-arm -M stm32vldiscovery -nographic -monitor none \
	  -serial stdio -icount shift=0 -kernel lab6_qemu.bin -S -s

gdb: lab6_qemu.elf
	gdb-multiarch -q -ex "target remote localhost:1234" lab6_qemu.elf

# ---------------- code size comparison ----------
SIZE_NAMES = 0_empty 1_sqrt_fix 2_sqrtf 3_sqrt_double 4_cbrt_fix 5_cbrtf 6_cbrt_double
SIZE_ELFS  = $(addprefix size_,$(addsuffix .elf,$(SIZE_NAMES)))

size_%.elf: size_test.c roots.c roots.h
	$(CC) $(CFLAGS) -DVARIANT=$(firstword $(subst _, ,$*)) -o $@ size_test.c roots.c $(LDFLAGS) $(LDLIBS)

size: $(SIZE_ELFS) lab6.elf
	@arm-none-eabi-size $(SIZE_ELFS)
	@echo
	@echo "Size of the root functions themselves (bytes, from the symbol table):"
	@arm-none-eabi-nm --print-size --size-sort -t d lab6.elf | \
	  grep -iE ' (isqrt32|isqrt64|isqrt64_bitwise|sqrt_fix|icbrt64|cbrt_fix|sqrtf|sqrt|__ieee754_sqrtf?|cbrtf?|__aeabi_uldivmod|__udivmoddi4)$$'

# ---------------- real board -------------------
flash: lab6.bin
	stm32flash -w lab6.bin -v -g 0x0 $(PORT)

term:
	minicom -D $(PORT) -b 115200

clean:
	rm -f *.elf *.bin *.o test_pc

.PHONY: all test qemu qemu-gdb gdb size flash term clean
