#ifndef VGA_H_
#define VGA_H_

#include "types.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_32K_MMAP ((u16*)0xB8000)


void term_init(void);

void term_set_cursor_offset(u16 offset);
u16 term_get_cursor_offset(void);

__attribute__((unused))
void term_putch(char c);

__attribute__((unused))
void term_putsn(const char *str, int len);
void term_puts(const char *str);

#endif

