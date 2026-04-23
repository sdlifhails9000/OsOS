#ifndef IO_H_
#define IO_H_

#include "types.h"

typedef u16 port_t;

__attribute__((always_inline))
inline void outb(port_t port, u8 data) {
    asm volatile (
        "outb %b1, %w0;"
        :
        : "d" (port), "a" (data)
    );
}

__attribute__((always_inline))
inline u8 inb(port_t port) {
    u8 retval = 0;
    asm volatile (
        "inb %w1, %b0;"
        : "=a" (retval)
        : "d" (port)
    );

    return retval;
}

__attribute__((always_inline))
inline void outw(port_t port, u16 data) {
    asm volatile (
        "outb %w1, %w0;"
        :
        : "d" (port), "a" (data)
    );
}

__attribute__((always_inline))
inline u16 inw(port_t port) {
    u16 retval = 0;
    asm volatile (
        "inb %w1, %w0;"
        : "=a" (retval)
        : "d" (port)
    );

    return retval;
}

__attribute__((always_inline))
inline void outl(port_t port, u32 data) {
    asm volatile (
        "outb %l1, %w0;"
        :
        : "d" (port), "a" (data)
    );
}

__attribute__((always_inline))
inline u32 inl(port_t port) {
    u32 retval = 0;
    asm volatile (
        "inb %w1, %l0;"
        : "=a" (retval)
        : "d" (port)
    );

    return retval;
}

#endif
