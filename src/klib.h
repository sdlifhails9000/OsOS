#ifndef KLIB_H_
#define KLIB_H_

#define NULL ((void*)0x00)

#define stop() \
    do { \
        for (;;) { \
            asm volatile ("hlt;"); \
        } \
    } while (0)

#define mark_unused(x) (void)x;

#endif
