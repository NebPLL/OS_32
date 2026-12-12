#ifndef PRINTK_H
#define PRINTK_H

#include <stdarg.h>
#include <stdint.h>

void vprintk(const char *data, va_list args);
void printk(const char *data, ...);

#endif // VMM_H
