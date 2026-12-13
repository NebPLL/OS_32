#include <kernel/heap.h>
#include <kernel/paging.h>
#include <kernel/panic.h>
#include <kernel/vmm.h>

#include <stdbool.h>
#include <stdint.h>

#define STARTER_BLOCK_PAGES 4
#define STARTER_BLOCK_SIZE (STARTER_BLOCK_PAGES * 4096)
#define ALIGNMENT 16
#define MIN_SPLIT_SIZE ALIGNMENT
#define MAX_ALLOC_SIZE (512 * 1024 * 1024 - sizeof(struct block))
#define MAGIC_NUMBER 0x7C3A91E5u

struct block {
  size_t block_size;
  bool free;
  struct block *next_block;
  uint32_t magic_number;
} __attribute__((aligned(16)));

static struct block *starter_block;
static struct block *last_block;

static void *use_block(struct block *block, size_t needed_size) {
  size_t real_block_size = block->block_size - sizeof(struct block);

  if (real_block_size >= needed_size + sizeof(struct block) + MIN_SPLIT_SIZE) {
    struct block *rest = (struct block *)((uint8_t *)(block + 1) + needed_size);

    rest->block_size = block->block_size - needed_size - sizeof(struct block);
    rest->free = true;
    rest->next_block = block->next_block;
    rest->magic_number = MAGIC_NUMBER;

    if (rest->next_block == NULL) {
      last_block = rest;
    }

    block->block_size = needed_size + sizeof(struct block);
    block->next_block = rest;
    block->free = false;
    block->magic_number = MAGIC_NUMBER;

    return (void *)(block + 1);
  }

  if (real_block_size >= needed_size) {
    block->free = false;
    return (void *)(block + 1);
  }

  return NULL;
}

void *kmalloc(size_t size) {
  if (size > MAX_ALLOC_SIZE) {
    return NULL;
  }

  if (starter_block == NULL) {
    panic("kmalloc: starter_block is NULL\n");
  }

  if (size == 0) {
    return NULL;
  }

  size_t needed_size = ((size + ALIGNMENT - 1) / ALIGNMENT) * ALIGNMENT;

  struct block *current_block = starter_block;
  while (current_block != NULL) {
    if (current_block->free) {
      void *ptr = use_block(current_block, needed_size);
      if (ptr != NULL) {
        return ptr;
      }
    }

    current_block = current_block->next_block;
  }

  uint32_t needed_pages = (needed_size + sizeof(struct block) + 4095) / 4096;

  struct block *new_block = vmm_page(needed_pages, PAGE_PRESENT | PAGE_RW);
  if (new_block == NULL) {
    return NULL;
  }

  new_block->block_size = needed_pages * 4096;
  new_block->free = true;
  new_block->next_block = NULL;
  new_block->magic_number = MAGIC_NUMBER;

  last_block->next_block = new_block;
  last_block = new_block;

  return use_block(new_block, needed_size);
}

void kfree(void *ptr) {
  struct block *block = (struct block *)ptr - 1;

  if (ptr == NULL) {
    return;
  }

  if (block->magic_number != MAGIC_NUMBER) {
    panic("kfree: MAGIC_NUMBER is false\n");
  }

  if (block->free) {
    panic("kfree: Double Free\n");
  }

  block->free = true;

  if (block->next_block != NULL && block->next_block->free &&
      (uint8_t *)block + block->block_size == (uint8_t *)block->next_block) {
    if (last_block == block->next_block) {
      last_block = block;
    }

    block->block_size = block->block_size + block->next_block->block_size;
    block->next_block = block->next_block->next_block;
  }

  if (starter_block == block) {
    return;
  }

  struct block *i_block = starter_block;

  while (i_block->next_block != block) {
    i_block = i_block->next_block;
  }

  if ((uint8_t *)i_block + i_block->block_size != (uint8_t *)block) {
    return;
  }

  if (i_block->free) {

    if (last_block == block) {
      last_block = i_block;
    }

    i_block->next_block = i_block->next_block->next_block;
    i_block->block_size = i_block->block_size + block->block_size;
    return;
  }
}

void heap_init(void) {
  struct block *start_block_pages =
      vmm_page(STARTER_BLOCK_PAGES, PAGE_PRESENT | PAGE_RW);
  if (start_block_pages == NULL) {
    panic("heap_init: Error allocating pages\n");
  }

  start_block_pages->block_size = STARTER_BLOCK_SIZE;
  start_block_pages->free = true;
  start_block_pages->next_block = NULL;
  start_block_pages->magic_number = MAGIC_NUMBER;

  starter_block = start_block_pages;
  last_block = start_block_pages;
}
