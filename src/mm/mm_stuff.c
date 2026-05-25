#include "klib.h"

#include "mm_stuff.h"

#define MAX_MEM_BLOCKS 32

extern u32 _kernel_end;
extern u32 _kernel_start;

// Just a bunch useful information if we wanna allocate physical memory pages
static struct PhysicalMemBlock regions[MAX_MEM_BLOCKS] = {};
static u32 *pmm_bitmap = &_kernel_end;

static usize pmm_bitmap_size        = 0;
static usize pmm_n_physical_regions = 0;
static uptr highmem_base            = (uptr)NULL;
static usize highmem_size           = 0;

static inline uptr _align_up(uptr addr, usize size) {
    return (addr + size - 1) & ~(size - 1);
}

static inline uptr _align_down(uptr addr, usize size) {
    return addr & ~(size - 1);
}

static void _mark_as_unused(uptr base, usize size) {
    // align the base and size to page boundaries
    uptr aligned_base = _align_up(base, 4096);
    uptr aligned_end = _align_down(base + size, 4096);
    
    if (aligned_base >= aligned_end) {
        return;
    }

    for (uptr j = aligned_base; j < aligned_end; j += 4096) {
        usize page_index  = j / 4096;
        usize word_index  = page_index / 32;
        usize bit_index   = page_index % 32;

        pmm_bitmap[word_index] &= ~(1U << bit_index);
    }
}

static void _mark_as_used(uptr base, usize size) {
    // align the base and size to page boundaries
    uptr aligned_base = _align_down(base, 4096);
    usize aligned_end = _align_up(base + size, 4096);
    
    if (aligned_base >= aligned_end) {
        return;
    }

    for (uptr j = aligned_base; j < aligned_end; j += 4096) {
        usize page_index  = j / 4096;
        usize word_index  = page_index / 32;
        usize bit_index   = page_index % 32;

        pmm_bitmap[word_index] |= 1U << bit_index;
    }
}


static void _init_bitmap() {
    usize mem_max = highmem_base + highmem_size;
    usize n_pages = mem_max / 4096;
    pmm_bitmap_size = n_pages / (sizeof(*pmm_bitmap) * 8);

    for (usize i = 0; i < pmm_bitmap_size; i++) {
        pmm_bitmap[i] = ~0U;
    }

    for (usize i = 0; i < pmm_n_physical_regions; i++) {
        // if the type is available, set it to unused
        // only a start
        struct PhysicalMemBlock block = regions[i];
        
        if (block.type != BLOCK_TYPE_AVAILABLE) {
            _mark_as_used(block.base, block.size);
        } else {
            _mark_as_unused(block.base, block.size);
        }
    }
}

void pmm_add_region(uptr base, usize size, enum PhysicalMemBlockType type) {
    if (pmm_n_physical_regions >= MAX_MEM_BLOCKS) {
        kprintf("Max memory regions limit reached\n");
        return;
    }

    regions[pmm_n_physical_regions] = (struct PhysicalMemBlock){
        .base = base,
        .size = size,
        .type = type,
    };
    pmm_n_physical_regions++;
}

void pmm_init(uptr _highmem_base, uptr _highmem_size) {
    highmem_base = _highmem_base;
    highmem_size = _highmem_size;

    _init_bitmap();

    // Mark kernel mem as used (and the bitmap)
    _mark_as_used((uptr)&_kernel_start,
        (usize)((uptr)&_kernel_end - (uptr)&_kernel_start) + pmm_bitmap_size*sizeof(*pmm_bitmap));

    // Mark low mem as used
    _mark_as_used(0x00, (usize)&_kernel_start);
}

void *pmm_alloc_page() {
    for (usize i = 0; i < pmm_bitmap_size; i++) {
        if (pmm_bitmap[i] == ~0U) {
            continue;
        }

        for (u32 j = 1; j != 0; j <<= 1) {
            if (j & pmm_bitmap[i]) {
                continue;
            }

            pmm_bitmap[i] |= j;
            uptr base = (i*32 + __builtin_ctz(j)) * 4096;
            return (void*)base;
        }
    }

    kprintf("pmm_alloc_page: all pages used\n");
    return NULL;
}

void pmm_dealloc_page(void *addr) {
    uptr aligned_addr = _align_down((uptr)addr, 4096);
    usize page_index  = (usize)aligned_addr / 4096;
    usize word_index  = page_index / 32;
    usize bit_index   = page_index % 32;

    if (word_index >= pmm_bitmap_size) {
        kprintf("pmm_dealloc_page: address, %p, out of range\n",  addr);
        return;
    }

    if (!(pmm_bitmap[word_index] & (1U << bit_index))) {
        kprintf("pmm_dealloc: double free detected at %p\n", addr);
        return;
    }

    pmm_bitmap[word_index] &= ~(1U << bit_index);
}
