#include "io.h"
#include "types.h"
#include "vga.h"

static u16 *vga_mem = VGA_32K_MMAP;

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

static void mem_move(void *dest, void *src, u64 len) {
    if (dest == src || len <= 0) {
        return;
    }

    char *_dest = dest;
    char *_src = src;

    if (_src + len < _dest + len && _src + len > _dest) {
        u64 i = len - 1;
        do {
            _dest[i] = _src[i];
            i--;
        } while (i > 0);

        return;
    }

    for (u64 i = 0; i < len; i++) {
        _dest[i] = _src[i];
    }
}

void term_set_cursor_offset(u16 offset) {
    outb(0x03D4, 0x0F);
    outb(0x03D5, (u8)(offset & 0xFF));

    outb(0x03D4, 0x0E);
    outb(0x03D5, (u8)((offset >> 8) & 0xFF));
}

u16 term_get_cursor_offset(void) {
    u16 offset = 0;

    outb(0x03D4, 0x0F);
    offset |= (u16)inb(0x03D5);

    outb(0x03D4, 0x0E);
    offset |= (u16)inb(0x03D5) << 8;

    return offset;
}

__attribute__((unused))
void term_putch(char c) {
    u16 offset = term_get_cursor_offset();

    if (c != '\n') {
        offset++;
        vga_mem[offset] = (u16)c;
    } else {
        offset += VGA_WIDTH - offset % VGA_WIDTH;
    }

    if (offset >= VGA_WIDTH * VGA_HEIGHT) {
        offset -= VGA_WIDTH;
        mem_move(vga_mem, &vga_mem[VGA_WIDTH], VGA_WIDTH * (VGA_HEIGHT - 1) * sizeof(u16));
        for (u16 i = offset; i < VGA_HEIGHT * VGA_WIDTH; i++) {
            vga_mem[i] = (u16)' ';
        }
    }

    term_set_cursor_offset(offset);
}

void term_puts(const char *str) {
    u16 offset = term_get_cursor_offset();

    for (u16 i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            offset += VGA_WIDTH - offset % VGA_WIDTH;
        } else {
            vga_mem[offset] = str[i];
            offset++;
        }

        if (offset >= VGA_WIDTH * VGA_HEIGHT) {
            offset -= VGA_WIDTH;
            mem_move(vga_mem, &vga_mem[VGA_WIDTH], VGA_WIDTH * (VGA_HEIGHT - 1) * sizeof(u16));
            for (u16 i = offset; i < VGA_HEIGHT * VGA_WIDTH; i++) {
                vga_mem[i] = (u16)' ';
            }
        }
    }

    term_set_cursor_offset(offset);
}

__attribute__((unused))
void term_putsn(const char *str, int len) {
    u16 offset = term_get_cursor_offset();

    for (u16 i = 0; i < len; i++) {
        if (str[i] != '\n') {
            offset += VGA_WIDTH - offset % VGA_WIDTH;
        } else {
            vga_mem[offset] = str[i];
            offset++;
        }

        if (offset >= VGA_WIDTH * VGA_HEIGHT) {
            offset -= VGA_WIDTH;
            mem_move(vga_mem, &vga_mem[VGA_WIDTH], VGA_WIDTH * (VGA_HEIGHT - 1) * sizeof(u16));
            for (u16 i = offset; i < VGA_HEIGHT * VGA_WIDTH; i++) {
                vga_mem[i] = (u16)' ';
            }
        }
    }

    term_set_cursor_offset(offset);
}

void term_init(void) {
    /* Select 32K memory map (0xB8000 - 0xBFFFF) */
    outb(0x03CE, 0x06);
    outb(0x03CF, (inb(0x03CF) & ~0xC) | (0x3 << 2));

    /* Enable the cursor if it was disabled */
    outb(0x03D4, 0x0A);
    outb(0x03D5, 0);

    outb(0x3D4, 0x0B);
    outb(0x03D5, (inb(0x03D5) & 0xE) | 15);

    term_set_cursor_offset(0);

    for (u16 i = 0; i < VGA_HEIGHT * VGA_WIDTH; i++) {
        vga_mem[i] = (u16)' ';
    }
}

