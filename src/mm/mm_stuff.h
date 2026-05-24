#ifndef MM_H_
#define MM_H_

#include "types.h"

enum PhysicalMemBlockType {
    BLOCK_TYPE_AVAILABLE = 1,
    BLOCK_TYPE_RESERVED,
    BLOCK_TYPE_ACPI_RECLAIMABLE,
    BLOCK_TYPE_NVS,
    BLOCK_TYPE_BADRAM,
};

struct PhysicalMemBlock {
    uptr base;
    u64 size;
    enum PhysicalMemBlockType type;
};

// You must initialize it first btw (if you didn't know ;) )
void pmm_add_region(uptr base, usize size, enum PhysicalMemBlockType type);
void pmm_init(uptr highmem_base, uptr highmem_size);
void *pmm_alloc_page();
void pmm_dealloc_page(void *addr);

#endif
