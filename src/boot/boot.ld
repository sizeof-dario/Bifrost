OUTPUT_FORMAT("elf32-i386")

SECTIONS
{
    . = 0x7C00;

    .text : {    
        */boot.o(.text)
    }

    .data : { 
        __BOOT2_START = .;
        *(.data)
    }

    .rodata : { *(.rodata) }

    .text2 : {
        *(.text)
        . = ALIGN(0x200);
        __BOOT2_END = .;
    } = 0x0000

    /* . = ALIGN(0x10); */
    .bss : {
        __BSS_START = .;
        *(.bss) 
        . = ALIGN(0x10);
        __BSS_END = .;
    }

    /* debug sections */
    .debug_line     0 : { *(.debug_line) }
    .debug_info     0 : { *(.debug_info) }
    .debug_aranges  0 : { *(.debug_aranges) }
    .debug_macro    0 : { *(.debug_macro) }
    .debug_line_str 0 : { *(.debug_line_str) }
    .debug_frame    0 : { *(.debug_frame) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_str      0 : { *(.debug_str) }
    
    /DISCARD/ : {
        *(.comment .got .got.plt .rel.got .iplt .rel.iplt .igot.plt)
	}

    ASSERT(. <= 0xFFFF, "Bootloader too big!")
}
