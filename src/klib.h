#ifndef KLIB_H_
#define KLIB_H_

#include "kprintf.h"
#include "types.h"

#define stop() \
    do { \
        for (;;) { \
            asm volatile ("hlt;"); \
        } \
    } while (0)

#define mark_unused(x) (void)x;

#endif
