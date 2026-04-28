#ifndef IDT_H_
#define IDT_H_

#include "types.h"

#define IDT64_TRAP_GATE         0x0E
#define IDT64_INTERRUPT_GATE    0x0F

#define IDT64_RING0             0x00
#define IDT64_RING1             0x20
#define IDT64_RING2             0x40
#define IDT64_RING3             0x60

#define IDT64_PRESENT           0x80

enum {
    DIVIDE_ERROR_EXCEPTION = 0,
    DEBUG_EXCEPTION,
    NMI_INTERRUPT,
    BREAKPOINT_EXCEPTION,
    OVERFLOW_EXCEPTION,
    BOUND_EXCEPTION,
    INVALID_OPCODE_EXCEPTION,
    DEVICE_NOT_AVAIL_EXCEPTION,
    DOUBLE_FAULT_EXCEPTION,
    COPROCESSOR_SEGMENT_OVERRUN,
    INVALID_TSS_EXCEPTION,
    SEGMENT_NOT_PRESENT,
    STACK_FAULT_EXCEPTION,
    GENERAL_PROTECTION_EXCEPTION,
    PAGE_FAULT_EXCEPTION,
    FPU_FLOATING_POINT_ERROR,
    ALIGNEMENT_CHECK_EXCEPTION,
    MACHINE_CHECK_EXCEPTION,
    SIMD_FLOATING_POINT_EXCEPTION,
    VIRT_EXCEPTION,
    CONTROL_PROT_EXCEPTION,
};

struct IDT64Entry {
    u16     function_ptr_0_15;
    u16     cs;
    u8      ist;
    u8      type;
    u16     function_ptr_16_31;
    u32     function_ptr_32_63;
    u32     reserved;
} __attribute__((packed));

struct IDT64Selector {
    u16 limit;
    struct IDT64Entry *base;
} __attribute__((packed));

void add_idt64_entry(struct IDT64Entry *IDT64, void *handler, u8 index, u8 interrupt_stack_table, u8 type);
void load_idt64(struct IDT64Selector *selector);
void init_idt();

#endif

