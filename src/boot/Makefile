.PHONY: all clean

AS = ~/opt/cross/bin/i686-elf-as
CC = ~/opt/cross/bin/i686-elf-gcc

# Assembler flags
AS_FLAGS =

# Compiler flags
#
# -m16: tell GCC to compiler 32-bit code for 16-bit architecture
# -ffreestanding: tell GCC not to assume an OS or the libc are present
# -MD: tell GCC to generate dependency files for headers
# -MP: tell GCC to generate empty rules for headers (needed to avoid errors if
#	   headers change)
# -O0: tell GCC to disable optimizations
# -c: tell GCC to only compile and not attempt linking
CC_FLAGS = -m16 -ffreestanding -MD -MP -O0 -c

OBJECTS = boot.o bioscall.o boot2.o a20.o
DEPENDENCIES = ${patsubst %.o,%.d,${OBJECTS}}

all: ${OBJECTS}

-include ${DEPENDENCIES}

%.o: %.S ${AS} Makefile
	${AS} ${AS_FLAGS} $< -o $@

%.o: %.c ${CC} Makefile
	${CC} ${CC_FLAGS} $< -o $@

clean:
	rm -f ${OBJECTS} ${DEPENDENCIES}
