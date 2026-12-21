#include "kernel/enter_usermode.h"
#include "kernel/vmm.h"
#include <kernel/gdt.h>
#include <kernel/heap.h>
#include <kernel/idt.h>
#include <kernel/multiboot.h>
#include <kernel/paging.h>
#include <kernel/panic.h>
#include <kernel/pic.h>
#include <kernel/pmm.h>
#include <kernel/printk.h>
#include <kernel/shell.h>
#include <kernel/timer.h>
#include <kernel/tty.h>

#include <lib/string.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error                                                                         \
    "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

extern char kernel_start[];
extern char kernel_end[];

void kernel_main(uint32_t magic, multiboot_info_t *mbi) {
  terminal_initialize();

  if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
    panic("Magic number is not right. Magic Number: 0x%X, Expected: "
          "0x%X\n",
          magic, MULTIBOOT_BOOTLOADER_MAGIC);
  }

  gdt_init();
  idt_init();
  pic_init();
  setup_timer();

  __asm__ volatile("sti"); // Activated Hardware interrupts.
  init_bitmap(mbi);
  paging_init();
  heap_init();
  enter_usermode_init();

  /*
  shell_exec();

  for (;;)
    __asm__ volatile("hlt");
  */
}
