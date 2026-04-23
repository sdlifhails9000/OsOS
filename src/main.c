#include "multiboot.h"
#include "serial.h"
#include "kprintf.h"
#include "IDT.h"

#define stop() \
    do { \
        for (;;) { \
            asm volatile ("hlt;"); \
        } \
    } while (0)

#define for_each_tag(mb_info, tag) \
    for (struct multiboot_tag *tag = (struct multiboot_tag*)(mb_info + 8); \
         tag->type != MULTIBOOT_TAG_TYPE_END; \
         tag = (struct multiboot_tag*)((u64)tag + ((tag->size + 7) & ~7)))

void page_fault(void) {
    kprintf("PAGE FAULT!!!");
    stop();
}

void opcode_fault(void) {
    kprintf("ILLEGAL OPCODE!!!");
    stop();
}

void general_protection_fault(void) {
    kprintf("GP FAULT!!!");
    stop();
}

void div_by_zero_fault(void) {
    kprintf("DIVISION BY ZERO!!!");
    stop();
}

static struct IDT64Entry IDT64[256];

__attribute__((noreturn))
void kmain(u32 mb_magic, u64 mb_info) {
    serial_init();

    if (mb_magic != MULTIBOOT2_BOOTLOADER_MAGIC) {
        stop();
    }

    if ((mb_info & 7) != 0) {
        stop();
    }

    struct IDT64Selector selector = {
        .limit = sizeof(IDT64) - 1,
        .base = IDT64,
    };

    /* Good for simple debugging. */
    add_idt64_entry(IDT64, page_fault, PAGE_FAULT_EXCEPTION, 0, IDT64_TRAP_GATE | IDT64_RING0);
    add_idt64_entry(IDT64, general_protection_fault, GENERAL_PROTECTION_EXCEPTION, 0, IDT64_TRAP_GATE | IDT64_RING0);
    add_idt64_entry(IDT64, opcode_fault, INVALID_OPCODE_EXCEPTION, 0, IDT64_TRAP_GATE | IDT64_RING0);
    add_idt64_entry(IDT64, div_by_zero_fault, DIVIDE_ERROR_EXCEPTION, 0, IDT64_TRAP_GATE | IDT64_RING0);
    load_idt64(selector);

    __attribute__((unused))
    u32 total_size = *(u32*)mb_info;

    for_each_tag(mb_info, iter) {
        switch (iter->type) {
        case MULTIBOOT_TAG_TYPE_BOOT_LOADER_NAME: {
            struct multiboot_tag_string *tag = (struct multiboot_tag_string*)iter;
            kprintf("Bootloader: %s\n", tag->string);

            break;
        }

        case MULTIBOOT_TAG_TYPE_BASIC_MEMINFO: {
            struct multiboot_tag_basic_meminfo *tag = (struct multiboot_tag_basic_meminfo*)iter;
            kprintf("Lower memory: %d KiB, upper memory: %d KiB\n",
                (u32)tag->mem_lower,
                (u32)tag->mem_upper
            );

            break;
        }

        case MULTIBOOT_TAG_TYPE_MMAP: {
            struct multiboot_tag_mmap *tag = (struct multiboot_tag_mmap*)iter;
            static const char *TYPE_AS_STR[] = {
                [MULTIBOOT_MEMORY_RESERVED]         = "Reserved",
                [MULTIBOOT_MEMORY_BADRAM]           = "BadRAM",
                [MULTIBOOT_MEMORY_ACPI_RECLAIMABLE] = "ACPIReclaimable",
                [MULTIBOOT_MEMORY_NVS]              = "NVS",
                [MULTIBOOT_MEMORY_AVAILABLE]        = "Available",
            };

            for (u64 i = 0; (u64)&tag->entries[i] - (u64)iter < tag->size; i++) {
                kprintf("Region %d: Type: %s, Base: %p, Len: %d\n",
                    (u32)i,
                    TYPE_AS_STR[tag->entries[i].type],
                    (void*)tag->entries[i].addr,
                    (u32)tag->entries[i].len
                );
            }
        }

        default:
            break;
        }

        continue;
    }

    stop();
}

