#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>

void heap_init(void);

void kfree(void *ptr);
void *kmalloc(size_t size);

#endif
