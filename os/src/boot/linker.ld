ENTRY(_start)

SECTIONS {
    . = 0x7C00;

    .boot : {
        src/boot/boot.o(.text)
        src/boot/boot.o(.rodata)
        src/boot/boot.o(.data)
    }

    . = 0x8000;

    .text   : { *(.text)   }
    .rodata : { *(.rodata) }
    .data   : { *(.data)   }

    .bss : {
        _bss_start = .;
        *(.bss)
        *(COMMON)
        _bss_end = .;
    }

    .padding : {
        . = ALIGN(512);
        BYTE(0)
    }
}
