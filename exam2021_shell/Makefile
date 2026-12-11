# Exam 2021: shell trajectory, float then fixed point, PC then STM32 (QEMU)
#
#   make                      PC, float           -> ./shell
#   make PROGRAMME=shell_fixed                     PC, fixed point (Q7)
#   make DRAG=1  /  make ACCEL=1                    with air drag (Q12) / gun acceleration (Q11)
#   make stm32                STM32: shell_qemu.bin (QEMU) + shell.bin (board)  (Q8)
#   make qemu                 run shell_qemu.bin in QEMU (Q9)
#   make all-results          every case of the report, PC and QEMU
#   make clean

PROGRAMME = shell_float        # Q4/Q7: the ONLY line to change (shell_fixed)

DEFS  = -DHEADER=\"$(PROGRAMME).h\"
ifdef DRAG
DEFS += -DDRAG
endif
ifdef ACCEL
DEFS += -DACCEL
endif
PROG  = $(strip $(PROGRAMME))

# ---------------- PC ----------------
shell: main.c $(PROG).c $(PROG).h
	gcc -Wall -O2 $(DEFS) -o shell main.c $(PROG).c
	./shell

# ---------------- STM32 (Q8) ----------------
LIB     = $(HOME)/Microcontrollers/Firmware/libs/libopencm3
ARMCC   = arm-none-eabi-gcc
ARMFLAGS = -Wall -mthumb -mcpu=cortex-m3 -msoft-float -DSTM32F1 -DSTM32 -Os -I$(LIB)/include -I..
LDFLAGS = --static -nostartfiles -T../stm32f1.ld -L$(LIB)/lib --specs=nano.specs --specs=nosys.specs
LDLIBS  = -lopencm3_stm32f1

stm32: main.c $(PROG).c $(PROG).h
	$(ARMCC) $(ARMFLAGS) $(DEFS) -DQEMU -o shell_qemu.elf main.c $(PROG).c ../uart_f1.c $(LDFLAGS) $(LDLIBS)
	$(ARMCC) $(ARMFLAGS) $(DEFS)        -o shell.elf      main.c $(PROG).c ../uart_f1.c $(LDFLAGS) $(LDLIBS)
	arm-none-eabi-objcopy -Obinary shell_qemu.elf shell_qemu.bin
	arm-none-eabi-objcopy -Obinary shell.elf shell.bin

qemu: stm32
	qemu-system-arm -M stm32vldiscovery -nographic -monitor none -serial stdio \
	  -semihosting-config enable=on,target=native -kernel shell_qemu.bin

flash: stm32
	stm32flash -w shell.bin -v -g 0x0 /dev/ttyUSB0

all-results:
	@for opt in "" "DRAG=1" "ACCEL=1" "ACCEL=1 DRAG=1"; do \
	  for p in shell_float shell_fixed; do \
	    echo "===== PC   $$p $$opt"; $(MAKE) -s -B shell PROGRAMME=$$p $$opt | grep -v "^gcc"; done; \
	  echo "===== QEMU shell_fixed $$opt"; $(MAKE) -s -B qemu PROGRAMME=shell_fixed $$opt | grep -v "^arm\|^qemu"; done

clean:
	rm -f shell *.elf *.bin

.PHONY: stm32 qemu flash all-results clean
