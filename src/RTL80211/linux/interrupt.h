/* Interrupt/tasklet compatibility declarations are not implemented yet.
 * macOS interrupt delivery must use IOInterruptEventSource. */
#ifndef RTL8821CE_LINUX_INTERRUPT_H
#define RTL8821CE_LINUX_INTERRUPT_H
#include <stdint.h>
struct tasklet_struct;
struct irqaction;
typedef void (*irq_handler_t)(int, void *);
#endif
