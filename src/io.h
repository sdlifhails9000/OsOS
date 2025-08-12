#ifndef IO_H_
#define IO_H_

#include "types.h"

__attribute__((always_inline))
inline void outb(u16 port, u8 data) {
    asm volatile (
        "outb %b1, %w0;"
        :
        : "d" (port), "a" (data)
    );
}

__attribute__((always_inline))
inline u8 inb(u16 port) {
    u8 retval = 0;
    asm volatile (
        "inb %w1, %b0;"
        : "=a" (retval)
        : "d" (port)
    );

    return retval;
}

__attribute__((always_inline))
inline void outw(u16 port, u16 data) {
    asm volatile (
        "outb %w1, %w0;"
        :
        : "d" (port), "a" (data)
    );
}

__attribute__((always_inline))
inline u16 inw(u16 port) {
    u16 retval = 0;
    asm volatile (
        "inb %w1, %w0;"
        : "=a" (retval)
        : "d" (port)
    );

    return retval;
}

__attribute__((always_inline))
inline void outl(u16 port, u32 data) {
    asm volatile (
        "outb %l1, %w0;"
        :
        : "d" (port), "a" (data)
    );
}

__attribute__((always_inline))
inline u32 inl(u16 port) {
    u32 retval = 0;
    asm volatile (
        "inb %w1, %l0;"
        : "=a" (retval)
        : "d" (port)
    );

    return retval;
}

#endif
