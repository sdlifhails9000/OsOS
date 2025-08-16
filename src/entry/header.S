#include "multiboot.h"
        
        .section ".multiboot"

header_start:
        .align MULTIBOOT_HEADER_ALIGN

        .long MULTIBOOT2_HEADER_MAGIC
        .long MULTIBOOT_ARCHITECTURE_I386
        .long header_end - header_start
        .long -(MULTIBOOT2_HEADER_MAGIC + MULTIBOOT_ARCHITECTURE_I386 + (header_end - header_start))

        .align MULTIBOOT_TAG_ALIGN

        .short MULTIBOOT_HEADER_TAG_END
        .short 0
        .long 8
header_end:

