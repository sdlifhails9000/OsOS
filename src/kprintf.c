#include <stdarg.h>

#include "serial.h"
#include "kprintf.h"
#include "types.h"

static void put_u64(u64 n) {
    if (n % 10 == n) {
        serial_putch((char)n + '0');
        return;
    }

    u32 mask = 1;
    u32 n_copy = n;
    while (n_copy % 10 != n_copy) {
        mask *= 10;
        n_copy /= 10;
    }

    while (mask > 0) {
        serial_putch((char)(n / mask) + '0');
        n %= mask;
        mask /= 10;
    }
}

static void put_i64(i64 n) {
    if (n < 0) {
        serial_putch('-');
        n = -n;
    }

    put_u64((u64)n);
}

static void put_hex(u64 n) {
    static const char *HEX_CHARS = "0123456789ABCDEF";

    for (i64 i = sizeof(u64) * 8 - 4; i >= 0; i -= 4) {
        serial_putch(HEX_CHARS[(n >> i) & 0xF]);
    }
}

void kprintf(const char *fmt, ...) {
    va_list args;

    va_start(args, fmt);

    for (u64 i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] != '%') {
            serial_putch(fmt[i]);
            continue;
        }

        if (fmt[i+1] == '\0') {
            va_end(args);
            return;
        }

        switch (fmt[i+1]) {
        case 's':
            serial_puts(va_arg(args, const char*));
            break;

        case 'c':
            serial_putch((char)va_arg(args, u32));
            break;

        case 'd':
            put_i64(va_arg(args, i32));
            break;

        case 'x':
            put_hex(va_arg(args, u32));
            break;

        case 'p':
            serial_puts("0x");
            put_hex((u64)va_arg(args, void*));
            break;
        
        default:
            va_end(args);
            return;
        }

        i++;
    }

    va_end(args);
}

