.PHONY: all run gdb clean

export PROJECTDIR := ${CURDIR}
export BUILDDIR := ${PROJECTDIR}/build

# Cross-tools
XPATH := ~/opt/cross/bin
export XCC := ${XPATH}/i686-elf-gcc
export XAS := ${XPATH}/i686-elf-as
export XLD := ${XPATH}/i686-elf-ld
export XOC := ${XPATH}/i686-elf-objcopy
QM := qemu-system-i386

all: ${BUILDDIR}/boot.bin

${BUILDDIR}/boot.bin: FORCE | ${XCC} ${XLD} ${XAS} ${XOC}
	${MAKE} -C src/boot $@

run: ${BUILDDIR}/boot.bin
	${QM} -drive file=$<,format=raw,index=0,media=disk -monitor stdio

gdb: ${BUILDDIR}/boot.bin
	${QM} -drive file=$<,format=raw,index=0,media=disk -monitor stdio -s -S

clean:
	${MAKE} -C src/boot $@

${XCC} ${XLD} ${XAS} ${XOC} &:
	bash setup.sh

FORCE:
