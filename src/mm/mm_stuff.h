#ifndef MM_H_
#define MM_H_

#include "types.h"

enum PhysicalMemBlockType {
    BLOCK_TYPE_RESERVED,
    BLOCK_TYPE_BADRAM,
    BLOCK_TYPE_ACPI_RECLAIMABLE,
    BLOCK_TYPE_NVS,
    BLOCK_TYPE_AVAILABLE,
};

struct PhysicalMemBlock {
    void *base;
    u64 size;
    enum PhysicalMemBlockType type;
};

void mm_init()

#endif
