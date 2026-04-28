#include "interrupts/IDT.h"
#include "interrupts/interrupt.h"
#include "types.h"

void add_idt64_entry(struct IDT64Entry *IDT64, void *handler, u8 index, u8 interrupt_stack_table, u8 type) {
    IDT64[index] = (struct IDT64Entry) {
        .function_ptr_0_15  = (u16)(((u64)handler >>  0) & 0xFFFF),
        .function_ptr_16_31 = (u16)(((u64)handler >> 16) & 0xFFFF),
        .function_ptr_32_63 = (u32)(((u64)handler >> 32) & 0xFFFFFFFF),
        .cs = 16, /* Index to __KERNEL_CS */
        .ist = interrupt_stack_table, /* index into the task state segment.
                                         Only necessary for critical faults
                                         where the original stack might be in
                                         a bad state */
        .type = type | IDT64_PRESENT,
        .reserved = 0,
    };
}

void load_idt64(struct IDT64Selector *selector) {
    asm volatile (
        "lidt (%0);"
        :
        : "r" (selector)
    );
}

static struct IDT64Entry idt64[48];
static struct IDT64Selector idt64_selector = {
    .base = idt64,
    .limit = sizeof(idt64) - 1,
};

extern void isr_0(void);
extern void isr_6(void);
extern void isr_13(void);
extern void isr_14(void);

void init_idt() {
    add_idt64_entry(idt64, ISR(0), 0, 0x00, IDT64_TRAP_GATE);
    add_idt64_entry(idt64, ISR(6), 6, 0x00, IDT64_TRAP_GATE);
    add_idt64_entry(idt64, ISR(13), 13, 0x00, IDT64_TRAP_GATE);
    add_idt64_entry(idt64, ISR(14), 14, 0x00, IDT64_TRAP_GATE);
    load_idt64(&idt64_selector);
}
