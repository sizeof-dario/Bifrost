/*
        A C function that fires a software interrupt requires to be written in
        assembly for two reasons. 
        
        The first one being the INT instruction only works with 8-bit immediate
        values. Since we want to be able to pass the interrupt vector as a
        parameter to the function, we need to resort to some self-modifying code
        shenanigans to change the actual opcode at runtime.

        The other issue is the report of bugs about some BIOSes interrupt
        routines modifying registers that are declared to be left unchanged.
        Because of this, we need to be extra careful about preserving the CPU
        state across the call.
*/

.globl bioscall

.section .text
.code16
bioscall:
        pushl   %ebp
        movl    %esp, %ebp

        # Save registers so that the BIOS doesn't mess with them.
        # NOTE: This creates a gap of 44 bytes between ebp and esp
        pushal
        pushw   %ds
        pushw   %es
        pushw   %fs
        pushw   %gs
        pushfl

        # Modify the INT instruction with the right interrupt vector
        movl    8(%ebp), %eax
        movb    %al, %cs:INT_IMM8

        # Save esp
        movl    %esp, %cs:ESP_TEMP

        # Clear IF and TF
        pushfl
        andl    $0xFFFFFCFF, (%esp)
        popfl

        # Update registers with struct registers fields
        movl    12(%ebp), %esp
        andl    $0xFFFFFCFF, (%esp)     # Clear IF an TF in the input struct
        popfl
        popw    %gs
        popw    %fs
        popw    %es
        popw    %ds
        popal

        # Restore esp
        movl    %cs:ESP_TEMP, %esp

        # Must serialize
        jmp     INT_BYTE

        # Actual int call ("invalid opcode" by default)
        INT_BYTE: .byte 0xCD
        INT_IMM8: .byte 0x06

        # Clear IF and TF (again, just in case the BIOS messed with them)
        pushfl
        andl    $0xFFFFFCFF, (%esp)
        popfl

        # Update struct registers fields with the interrupt output
        movl    %cs:ESP_TEMP, %esp      # Same as "movl 12(%ebp), %esp" but
        movl    56(%esp), %esp          #   preserves ebp
        leal    44(%esp), %esp          # Like "addl $44, %esp" but preserves CF
        pushal
        pushw   %ds
        pushw   %es
        pushw   %fs
        pushw   %gs
        pushfl

        # Restore esp
        movl    %cs:ESP_TEMP, %esp

        # Restore registers
        popfl
        popw    %gs
        popw    %fs
        popw    %es
        popw    %ds
        popal

        popl    %ebp
        retl

.section .bss
.balign 4
ESP_TEMP: .skip 4
