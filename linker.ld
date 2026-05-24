ENTRY("_start")

PHDRS {
    page_tables PT_LOAD FLAGS(6);
}

SECTIONS {
    . = 2M;

    _kernel_start = .;

    .text ALIGN(4K) : {
        *(.multiboot)
        *(.text)
    }

    .rodata ALIGN(4K) : {
        _rodata_start = .;
        *(.rodata)
    }

    .data ALIGN(4K) : {
        _data_start = .;
        *(.data)
    }

    .bss ALIGN(4K) (NOLOAD) : {
    _bss = .;
        *(COMMON)
        *(.bss)
    _ebss = .;
    }

    .page_tables ALIGN(4K) (NOLOAD) : {
        KEEP(*(.page_tables))
    } :page_tables

    _kernel_end = .;
}

