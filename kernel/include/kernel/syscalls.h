#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "kernel/idt.h"
void syscall_handler(struct registers *r);

#endif
