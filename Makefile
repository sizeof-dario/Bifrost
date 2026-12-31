.PHONY: all run gdb clean

export PROJECTDIR := ${CURDIR}
export BUILDDIR := ${PROJECTDIR}/build

# Cross-tools
export XCC := ~/opt/cross/bin/i686-elf-gcc
export XAS := ~/opt/cross/bin/i686-elf-as
export XLD := ~/opt/cross/bin/i686-elf-ld
QM := qemu-system-i386

all: ${BUILDDIR}/boot.bin

${BUILDDIR}/boot.bin: FORCE | ${XCC} ${XLD} ${XAS}
	${MAKE} -C src/boot $@

run: ${BUILDDIR}/boot.bin
	${QM} -drive file=$<,format=raw,index=0,media=disk -monitor stdio

gdb: ${BUILDDIR}/boot.bin
	${QM} -drive file=$<,format=raw,index=0,media=disk -monitor stdio -s -S

clean:
	${MAKE} -C src/boot $@

${XCC} ${XLD} ${XAS} &:
	bash setup.sh

FORCE:
