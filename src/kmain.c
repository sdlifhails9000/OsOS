#include "multiboot.h"
#include "io.h"
#include "types.h"

#define always_inlined __attribute__((always_inline)) inline

__attribute__((noreturn))
always_inlined static void stop() {
    for (;;) {
        asm volatile ("hlt;");
    }
}

__attribute__((noreturn))
void kmain(u32 mb_magic, struct multiboot_tag* mb_info) {
    if (mb_magic != MULTIBOOT2_BOOTLOADER_MAGIC) {
        stop();
    }

    stop();
}

