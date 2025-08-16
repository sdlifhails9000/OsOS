#ifndef KPRINTF_H_
#define KPRINTF_H_

__attribute__((format(printf, 1, 2)))
void kprintf(const char *fmt, ...);

#endif

