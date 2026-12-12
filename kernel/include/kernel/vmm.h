#ifndef VMM_H
#define VMM_H

#include <kernel/multiboot.h>
#include <stdint.h>

void *vmm_page(uint32_t count, uint32_t flags);
void vmm_free(void *addr, uint32_t count);

#endif
