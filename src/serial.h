#ifndef SERIAL_H_
#define SERIAL_H_

#define COM1_IO_PORT 0x3F8

int serial_init();
int serial_is_transmission_available();
void serial_putch(char ch);
void serial_puts(const char *s);

#endif
