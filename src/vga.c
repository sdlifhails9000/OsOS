#include <stdint.h>
#include <stddef.h>

#include "vga.h"
#include "io.h"

static struct {
    uint32_t x;
    uint32_t y;
    uint16_t *vga_mem;
} vga_state = {
    .x = 0,
    .y = 0,
    .vga_mem = VGA_MEM,
};

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg) {
    return fg | (bg << 4);
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | ((uint16_t)color << 8);
}

void term_clear() {
    vga_state.x = 0;
    vga_state.y = 0;

    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_state.vga_mem[i] = vga_entry(
            ' ',
            vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK)
        );
    }

    term_mvcursor(0, 0);
}

void term_putch_attr(char c, uint16_t color) {
    switch (c) {
    case '\n':
        vga_state.y++;
        vga_state.x = 0;
        break;

    default:
        vga_state.vga_mem[vga_state.y * VGA_WIDTH + vga_state.x] = vga_entry(c, color);
        vga_state.y = vga_state.x == VGA_WIDTH ? 0 : (vga_state.x + 1);
        vga_state.x = (vga_state.x + 1) % VGA_WIDTH;
    }

    term_mvcursor(vga_state.x, vga_state.y);
}

void term_putch(char c) {
    switch (c) {
    case '\n':
        vga_state.y++;
        vga_state.x = 0;
        break;

    default:
        vga_state.vga_mem[vga_state.y * VGA_WIDTH + vga_state.x] =
            vga_entry(c, vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
        vga_state.y += vga_state.x == VGA_WIDTH;
        vga_state.x = (vga_state.x + 1) % VGA_WIDTH;
    }

    term_mvcursor(vga_state.x, vga_state.y);
}

void term_puts(const char *str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        switch (str[i]) {
        case '\n':
            vga_state.y++;
            vga_state.x = 0;
            break;

        default:
            vga_state.vga_mem[vga_state.y * VGA_WIDTH + vga_state.x] =
                vga_entry(str[i], vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
            vga_state.y += vga_state.x == VGA_WIDTH;
            vga_state.x = (vga_state.x + 1) % VGA_WIDTH;
        }
    }

    term_mvcursor(vga_state.x, vga_state.y);
}

void term_putsn(const char *str, size_t len) {
    for (size_t i = 0; i < len; i++) {
        switch (str[i]) {
        case '\n':
            vga_state.y++;
            vga_state.x = 0;
            break;

        default:
            vga_state.vga_mem[vga_state.y * VGA_WIDTH + vga_state.x] =
                vga_entry(str[i], vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
            vga_state.y += vga_state.x == VGA_WIDTH;
            vga_state.x = (vga_state.x + 1) % VGA_WIDTH;
        }
    }

    term_mvcursor(vga_state.x, vga_state.y);
}

void term_mvcursor(uint32_t x, uint32_t y) {
    uint16_t pos = y * VGA_WIDTH + x;

    outb(0x03D4, 0x0F);
    outb(0x03D5, (uint8_t)(pos & 0xFF));

    outb(0x03D4, 0x0E);
    outb(0x03D5, (uint8_t)((pos >> 8) & 0xFF));
}

