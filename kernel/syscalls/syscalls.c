#include "kernel/printk.h"
#include <kernel/syscalls.h>
#include <stddef.h>

void sys_writer(int fd, const char *buf, size_t len) { printk(buf); }

void syscall_handler(struct registers *r) {
  switch (r->eax) {
  case 1: {
    sys_writer(r->ebx, (const char *)r->ecx, r->edx);

    break;
  }
  default: {
    printk("Unknown syscall number: 0x%x", r->eax);
  }
  }
}
