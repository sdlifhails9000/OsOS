#include "klib.h"
#include "interrupts/IDT.h"

// BASIC HANDLERS

// This should ideally be implemented by the memory manager subsystem.
// The page fault handler will handle lazy loading of pages
void page_fault(u64 a, u64 b) {
    (void)a;
    (void)b;
    kprintf("PAGE FAULT!!!");
    stop();
}

void opcode_fault(u64 a, u64 b) {
    (void)a;
    (void)b;
    kprintf("ILLEGAL OPCODE!!!");
    stop();
}

void general_protection_fault(u64 a, u64 b) {
    (void)a;
    (void)b;
    kprintf("GP FAULT!!!");
    stop();
}

void div_by_zero_fault(u64 a, u64 b) {
    (void)a;
    (void)b;
    kprintf("DIVISION BY ZERO!!!");
    stop();
}

static void (*handlers[])(u64 a, u64 b) = {
    [PAGE_FAULT_EXCEPTION] = page_fault,
    [INVALID_OPCODE_EXCEPTION] = opcode_fault,
    [GENERAL_PROTECTION_EXCEPTION] = general_protection_fault,
    [DIVIDE_ERROR_EXCEPTION] = div_by_zero_fault,
};

void interrupt_dispatcher(u64 interrupt_number, u64 exception_number) {
    kprintf("Interrupt# %d, Exception# %d\n", (u32)interrupt_number, (u32)exception_number);

    if (handlers[interrupt_number] != NULL) {
        handlers[interrupt_number](interrupt_number, exception_number);
    } else {
        kprintf("Has no handler\n");
    }
}
