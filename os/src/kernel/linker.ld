ENTRY(kmain)

SECTIONS {
    . = 0x200000;

    .text   : { *(.text)   }
    .rodata : { *(.rodata) }

    .data   : { *(.data)   }

    .bss : {
        _bss_start = .;
        *(.bss)
        *(COMMON)
        _bss_end = .;
    }
}
