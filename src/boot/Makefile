ifeq (${MAKELEVEL},0)
${error ${abspath ${lastword ${MAKEFILE_LIST}}} cannot be run directly}
endif

.PHONY: all clean

# Compiler flags
#
# -m16: tell GCC to compile 32-bit code for 16-bit architecture
# -ffreestanding: 
#		tell GCC not to assume an OS or the libc are present
# -MD: 	tell GCC to generate dependency files for headers
# -MP: 	tell GCC to generate empty rules for headers (needed to avoid errors if
#	   	headers change)
# -O0: 	tell GCC to disable optimizations
# -g3:  request debugging information to GCC with extra informations
# -c: 	tell GCC to only compile and not attempt linking
XCC_FLAGS := -m16 -ffreestanding -MD -MP -O0 -g3 -c

# Assembler flags
#
# -g:   request debugging information to AS
XAS_FLAGS := -g

# Linker flags
#
# -T boot.ld:
#		tell the linker to use "boot.ld" as linker script
# -Map=${BUILDDIR}/boot.map:
#		tell the linker to generate a linker map with provided path/name
# --orphan-handling=error:
#		tell the linker to treat orphan sections as errors
XLD_FLAGS := -T boot.ld -Map=${BUILDDIR}/boot.map --orphan-handling=error

# Objcopy flags
#
# -O binary:
#		tell objcopy to produce a flat binary
XOC_FLAGS := -O binary	

OBJECTS :=  ${BUILDDIR}/boot.o 		\
		  	${BUILDDIR}/bioscall.o	\
		  	${BUILDDIR}/boot2.o 	\
		  	${BUILDDIR}/a20.o

DEPENDENCIES := ${patsubst %.o,%.d,${OBJECTS}}

all: ${BUILDDIR}/boot.bin

-include ${DEPENDENCIES}

${BUILDDIR}/boot.bin: ${BUILDDIR}/boot.elf ${XOC} Makefile | ${BUILDDIR}
	${XOC} ${XOC_FLAGS} $< $@

${BUILDDIR}/boot.elf: ${OBJECTS} ${XLD} boot.ld Makefile | ${BUILDDIR}
	${XLD} ${XLD_FLAGS} ${OBJECTS} -o $@

${BUILDDIR}/%.o: %.S ${XAS} Makefile | ${BUILDDIR}
	${XAS} ${XAS_FLAGS} $< -o $@

${BUILDDIR}/%.o: %.c ${XCC} Makefile | ${BUILDDIR}
	${XCC} ${XCC_FLAGS} $< -o $@

${BUILDDIR}:
	mkdir -p $@

clean:
	rm -f ${OBJECTS} ${DEPENDENCIES} ${BUILDDIR}/boot.*
