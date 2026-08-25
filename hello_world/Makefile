# ------------------------------------------------------------------
# Makefile — STM32F103C8T6 (Blue Pill) + ST-Link V2
#
#   make          build
#   make flash    flash the board
#   make debug    start an OpenOCD GDB server on port 3333
#   make clean    remove build artifacts
# ------------------------------------------------------------------

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

TARGET  = blink
SRCS    = startup.c main.c

# -mcpu=cortex-m3  : the STM32F103's core
# -mthumb          : Thumb instruction set (the only one Cortex-M supports)
# -O0 -g3          : no optimization, full debug symbols
# -ffreestanding   : no standard library, no OS
CFLAGS  = -mcpu=cortex-m3 -mthumb \
          -Wall -Wextra \
          -O0 -g3 \
          -ffreestanding -fno-builtin

LDFLAGS = -T linker.ld -nostdlib -Wl,-Map=$(TARGET).map

all: $(TARGET).bin

$(TARGET).elf: $(SRCS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

flash: $(TARGET).bin
	st-flash write $(TARGET).bin 0x08000000

debug: $(TARGET).elf
	openocd -f interface/stlink.cfg \
	        -c "set CPUTAPID 0x2ba01477" \
	        -f target/stm32f1x.cfg

clean:
	rm -f $(TARGET).elf $(TARGET).bin $(TARGET).map

.PHONY: all flash debug clean
