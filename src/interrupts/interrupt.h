#ifndef INTERRUPT_H_
#define INTERRUPT_H_

#define __ISR(num) isr_##num
#define _ISR(num) __ISR(num)
#define ISR(num) _ISR(num)

#endif
