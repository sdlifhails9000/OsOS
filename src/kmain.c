#include "multiboot.h"
#include "io.h"
#include "types.h"

#define always_inlined __attribute__((always_inline)) inline

__attribute__((noreturn))
always_inlined void stop() {
    for (;;) {
        asm volatile ("hlt;");
    }
}

__attribute__((noreturn))
void kmain(u32 multiboot_magic, struct multiboot_tag* mb_info) {
    (void)mb_info;

    if (multiboot_magic != MULTIBOOT2_BOOTLOADER_MAGIC) {
        stop();
    }

    u16 *vga_mem = (u16*)0xB8000;
    vga_mem[0] = (u16)'A';

    stop();
}

