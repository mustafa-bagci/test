# Proje 01 — bare-metal UART (STM32L476RG)
#   make          -> build/firmware.elf ve .bin üretir
#   make size     -> flash/RAM kullanımını gösterir
#   make disasm   -> build/firmware.lst (assembly çıktısı) üretir
#   make flash    -> OpenOCD ile karta yükler (kart USB'ye takılı olmalı)
#   make clean

TARGET  := firmware
BUILD   := build
SRCS    := src/startup.c src/main.c

CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
OBJDUMP := arm-none-eabi-objdump
SIZE    := arm-none-eabi-size

# Cortex-M4F: Thumb komut seti, donanımsal FPU
CPU     := -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16

CFLAGS  := $(CPU) -std=c11 -Os -g3 \
           -Wall -Wextra -Werror -Wshadow -Wconversion \
           -ffunction-sections -fdata-sections \
           -ffreestanding -fno-common

# -nostdlib: Standart C kütüphanesi YOK. printf yok, malloc yok — her şey bizim elimizde.
LDFLAGS := $(CPU) -T linker.ld -nostdlib -Wl,--gc-sections -Wl,-Map=$(BUILD)/$(TARGET).map -lgcc

OBJS    := $(SRCS:%.c=$(BUILD)/%.o)

all: $(BUILD)/$(TARGET).bin size

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

size: $(BUILD)/$(TARGET).elf
	$(SIZE) $<

disasm: $(BUILD)/$(TARGET).elf
	$(OBJDUMP) -d -S $< > $(BUILD)/$(TARGET).lst
	@echo "-> $(BUILD)/$(TARGET).lst"

flash: $(BUILD)/$(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32l4x.cfg \
	        -c "program $< verify reset exit"

clean:
	rm -rf $(BUILD)

.PHONY: all size disasm flash clean
