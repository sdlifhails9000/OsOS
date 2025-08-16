#include "IDT.h"
#include "types.h"

void add_idt64_entry(struct IDT64Entry *IDT64, void *handler, u8 index, u8 interrupt_stack_table, u8 type) {
    IDT64[index] = (struct IDT64Entry) {
        .function_ptr_0_15  = (u16)(((u64)handler >>  0) & 0xFFFF),
        .function_ptr_16_31 = (u16)(((u64)handler >> 16) & 0xFFFF),
        .function_ptr_32_63 = (u16)(((u64)handler >> 32) & 0xFFFFFFFF),
        .cs = 16, /* Index to __KERNEL_CS */
        .ist = interrupt_stack_table,
        .type = type | IDT64_PRESENT,
        .reserved = 0,
    };
}

void load_idt64(struct IDT64Selector selector) {
    asm volatile (
        "lidt (%0);"
        :
        : "r" (&selector)
    );
}

