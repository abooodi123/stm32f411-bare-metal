# Shared build rules. Each example sets TARGET and DRIVERS, then includes this file.

ROOT    := ../..
CC       = arm-none-eabi-gcc
SIZE     = arm-none-eabi-size

# Cortex-M4 only executes Thumb instructions, hence -mthumb.
CFLAGS   = -mcpu=cortex-m4 -mthumb -std=gnu11 -O0 -g -Wall -Wextra
CFLAGS  += -DSTM32F411xE -I$(ROOT)/drivers -isystem $(ROOT)/third_party/cmsis

# -nostdlib: no C library or default startup files; both come from common/.
LDSCRIPT = $(ROOT)/common/stm32_ls.ld
LDFLAGS  = -mcpu=cortex-m4 -mthumb -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(TARGET).map

VPATH    = $(ROOT)/common:$(ROOT)/drivers
OBJS     = main.o stm32f411_startup.o $(DRIVERS:.c=.o)

all: $(TARGET).elf

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

$(TARGET).elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

# Program the board through the on-board ST-LINK.
flash: $(TARGET).elf
	openocd -f board/st_nucleo_f4.cfg -c "program $< verify reset exit"

clean:
	$(RM) *.o *.elf *.map

.PHONY: all flash clean
