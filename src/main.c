#include "multiboot.h"
#include "serial.h"
#include "interrupts/IDT.h"
#include "mm/mm_stuff.h"

#include "klib.h"

#define for_each_tag(mb_info, tag) \
    for (struct multiboot_tag *tag = (struct multiboot_tag*)(mb_info + 8); \
         tag->type != MULTIBOOT_TAG_TYPE_END; \
         tag = (struct multiboot_tag*)((u64)tag + ((tag->size + 7) & ~7)))


__attribute__((noreturn))
void kmain(u32 mb_magic, u64 mb_info) {
    if (mb_magic != MULTIBOOT2_BOOTLOADER_MAGIC) {
        stop();
    }

    if ((mb_info & 7) != 0) {
        stop();
    }

    serial_init();
    init_idt(); 

    uptr highmem_base = (uptr)NULL;
    usize highmem_size = 0;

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
            highmem_base = tag->mem_lower*1024 + 1;
            highmem_size = tag->mem_upper*1024;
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
                pmm_add_region(tag->entries[i].addr, tag->entries[i].len, tag->entries[i].type);
            }
        }

        default:
            break;
        }

        continue;
    }

    pmm_init(highmem_base, highmem_size);
    void *page = pmm_alloc_page();
    pmm_dealloc_page(page);

    stop();
}

