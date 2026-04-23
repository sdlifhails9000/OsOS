#include "serial.h"

#include "io.h"

int serial_init() {
    // clear interrupts
    outb(COM1_IO_PORT + 1, 0x00);

    // set DLAB (divisor latch access bit)
    outb(COM1_IO_PORT + 3, 0x80);

    // set divisor to 3 (base serial frequency is 115200 Hz so set baud to
    // 115200/3 Hz which is 38400 Hz)
    outb(COM1_IO_PORT + 0, 0x03);
    outb(COM1_IO_PORT + 1, 0x00);

    // set character size to 8 bits, parity to none, and one stop bit.
    // also disable DLAB
    outb(COM1_IO_PORT + 3, 0x03);

    // Enable the fifo buffer    
    outb(COM1_IO_PORT + 2, 0xC7);

    // Enable IRQs, RTS/DSR set
    outb(COM1_IO_PORT + 4, 0x0B);

    // Enable loopback mode for testing
    outb(COM1_IO_PORT + 4, 0x1E);
    
    // Output a test byte
    outb(COM1_IO_PORT + 0, 0xAE);
    
    // See if we get back 0xAE
    if (inb(COM1_IO_PORT + 0) != 0xAE) {
        return -1;
    }

    outb(COM1_IO_PORT + 4, 0x0F);
    return 0;
}

int serial_is_transmission_available() {
    return (inb(COM1_IO_PORT + 5) & (1 << 6)) != 0;
}

void serial_putch(char ch) {
    while (!serial_is_transmission_available()) {}

    // Output was a bit funky without this
    if (ch == '\n') {
        outb(COM1_IO_PORT, '\r');
    }

    outb(COM1_IO_PORT, ch);
}

void serial_puts(const char *s) {
    while (*s != '\0') {
        serial_putch(*s);
        s++;
    }
}
