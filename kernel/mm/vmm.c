#include "kernel/paging.h"
#include "kernel/panic.h"
#include "kernel/pmm.h"
#include <kernel/vmm.h>
#include <lib/string.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PAGE_SIZE 4096
#define BITMAP_ENTRIES 4096
#define TOTAL_PAGES (BITMAP_ENTRIES * 32)
#define VMM_START 0xD0000000

static uint32_t bitmap[BITMAP_ENTRIES];
static uint32_t smallest_unused_page = 0;

static void mark_used(uint32_t page) {
  uint32_t array_index = page / 32;
  uint32_t bit = page % 32;

  bitmap[array_index] |= 1u << bit;
}

static void mark_free(uint32_t page) {
  uint32_t array_index = page / 32;
  uint32_t bit = page % 32;

  bitmap[array_index] &= ~(1u << bit);
}

static bool page_used(uint32_t page) {
  uint32_t array_index = page / 32;
  uint32_t bit = page % 32;

  return bitmap[array_index] & (1u << bit);
}

static bool space_for_count(uint32_t i, uint32_t count) {
  for (uint32_t j = 0; j < count; j++) {
    if (i + count > TOTAL_PAGES) {
      return false;
    }

    if (page_used(i + j)) {
      return false;
    }
  }

  return true;
}

static void rollback(uint32_t start, uint32_t end) {
  for (uint32_t k = start; k < end; k++) {
    uint32_t phys = unmap_page(VMM_START + k * PAGE_SIZE);
    free_frame(phys);
    mark_free(k);
  }
}

void *vmm_page(uint32_t count, uint32_t flags) {
  if (count == 0 || count > TOTAL_PAGES) {
    return NULL;
  }

  for (uint32_t i = smallest_unused_page; i < TOTAL_PAGES; i++) {
    if (space_for_count(i, count)) {
      for (uint32_t j = i; j < i + count; j++) {
        uint32_t virt = VMM_START + j * PAGE_SIZE;
        mark_used(j);

        uint32_t new_frame = alloc_frame();

        if (new_frame == 0) {
          mark_free(j);
          rollback(i, j);
          return NULL;
        }

        if (!map_page(virt, new_frame, flags | PAGE_PRESENT)) {
          free_frame(new_frame);
          mark_free(j);
          rollback(i, j);
          return NULL;
        }

        memset((void *)virt, 0, PAGE_SIZE);
      }

      if (i == smallest_unused_page) {
        smallest_unused_page = i + count;
      }
      return (void *)(VMM_START + i * PAGE_SIZE);
    }
  }

  return NULL;
}

void vmm_free(void *addr, uint32_t count) {
  if (count == 0) {
    panic("vmm_free: count is 0\n", addr);
  }

  if (count > TOTAL_PAGES) {
    panic("vmm_free: count is larger than TOTAL_PAGES\n");
  }

  if ((uint32_t)addr < VMM_START) {
    panic("vmm_free: Addr is under VMM_START (%p)\n", addr);
  }

  if ((uint32_t)addr % PAGE_SIZE != 0) {
    panic("vmm_free: Addr is not 4kb aligned (%p)\n", addr);
  }

  uint32_t start = ((uint32_t)addr - VMM_START) / PAGE_SIZE;

  if (start + count > TOTAL_PAGES) {
    panic("vmm_free: start+count is larger than TOTAL_PAGES (%p)\n", addr);
  }

  for (uint32_t i = start; i <= start + count - 1; i++) {
    if (!page_used(i)) {
      panic("vmm_free: Double Free (%p)\n", addr);
    }
  }

  rollback(start, start + count);

  if (start < smallest_unused_page) {
    smallest_unused_page = start;
  }
}
