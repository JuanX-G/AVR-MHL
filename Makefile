SOURCE_FILES = $(shell find . -name '*.c')
MCU_NAME = atmega16

ELF_OUTPUT_NAME = build/main.elf
HEX_OUTPUT_NAME = build/main.hex
GCC_FLAGS = -Os -flto -Wextra -Wall -pedantic

CPU_FREQ = 8000000UL
.PHONY: build pack build-pack check-size clean

build-pack: build pack
build:
	mkdir -p build
	avr-gcc -mmcu=$(MCU_NAME) $(GCC_FLAGS) -DF_CPU=$(CPU_FREQ) -o $(ELF_OUTPUT_NAME) $(SOURCE_FILES)

pack:
	avr-objcopy -O ihex -j .text -j .data $(ELF_OUTPUT_NAME) $(HEX_OUTPUT_NAME)

check-size:
	avr-size --format=avr --mcu=$(MCU_NAME) $(ELF_OUTPUT_NAME)

clean:
	rm -rf ./build
