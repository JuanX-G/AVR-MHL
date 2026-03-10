SOURCE_FILES = ./drivers/*/*.c ./device_drivers/*/*.c main.c

MCU_NAME = atmega16
ELF_OUTPUT_NAME = main.elf
GCC_FLAGS = -Os -flto -Wextra -Wall -pedantic
CPU_FREQ = 8000000UL

build-pack:
	avr-gcc -mmcu=$(MCU_NAME) $(GCC_FLAGS) -DF_CPU=$(CPU_FREQ) -o $(ELF_OUTPUT_NAME) $(SOURCE_FILES)
	avr-objcopy -O ihex -j .text -j .data main.elf main.hex

check-size:
	avr-size --format=avr --mcu=$(MCU_NAME) $(ELF_OUTPUT_NAME)
