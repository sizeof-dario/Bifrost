.PHONY: all clean

CC := ~/opt/cross/bin/i686-elf-gcc
AS := ~/opt/cross/bin/i686-elf-as
LD := ~/opt/cross/bin/i686-elf-ld

DEST_DIR ?= ../../build/boot

# Compiler flags
#
# -m16: tell GCC to compile 32-bit code for 16-bit architecture
# -ffreestanding: 
#		tell GCC not to assume an OS or the libc are present
# -MD: 	tell GCC to generate dependency files for headers
# -MP: 	tell GCC to generate empty rules for headers (needed to avoid errors if
#	   	headers change)
# -O0: 	tell GCC to disable optimizations
# -c: 	tell GCC to only compile and not attempt linking
CC_FLAGS := -m16 -ffreestanding -MD -MP -O0 -c

# Assembler flags
AS_FLAGS :=

# Linker flags
#
# -T boot.ld:
#		tell the linker to use "boot.ld" as linker script
# -Map=${DEST_DIR}/boot.map:
#		tell the linker to generate a linker map with provided path/name
# --orphan-handling=error:
#		tell the linker to treat orphan sections as errors
LD_FLAGS := -T boot.ld -Map=${DEST_DIR}/boot.map --orphan-handling=error

OBJECTS :=  ${DEST_DIR}/boot.o 		\
		  	${DEST_DIR}/bioscall.o	\
		  	${DEST_DIR}/boot2.o 	\
		  	${DEST_DIR}/a20.o

DEPENDENCIES := ${patsubst %.o,%.d,${OBJECTS}}

all: ${DEST_DIR}/boot.bin

-include ${DEPENDENCIES}

${DEST_DIR}/boot.bin: ${OBJECTS} ${LD} boot.ld Makefile | ${DEST_DIR}
	${LD} ${LD_FLAGS} ${OBJECTS} -o $@

${DEST_DIR}/%.o: %.S ${AS} Makefile | ${DEST_DIR}
	${AS} ${AS_FLAGS} $< -o $@

${DEST_DIR}/%.o: %.c ${CC} Makefile | ${DEST_DIR}
	${CC} ${CC_FLAGS} $< -o $@

${DEST_DIR}:
	mkdir -p $@

clean:
	rm -f ${OBJECTS} ${DEPENDENCIES} ${DEST_DIR}/boot.*
