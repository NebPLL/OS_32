#include "kernel/panic.h"
#include "kernel/printk.h"
#include <stdarg.h>

void panic(const char *fmt, ...) {
  __asm__ volatile("cli");

  printk("\n*** KERNEL PANIC ***\n");

  va_list args;
  va_start(args, fmt);
  vprintk(fmt, args);
  va_end(args);

  printk("\nSystem halted.\n");

  for (;;) {
    __asm__ volatile("cli; hlt");
  }
}
