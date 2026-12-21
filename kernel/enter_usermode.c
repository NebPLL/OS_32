#include "kernel/paging.h"
#include "kernel/vmm.h"
#include <kernel/enter_usermode.h>

extern void enter_usermode(uint32_t entry_addr, uint32_t user_stack);

void test_funktion() {
  char text[] = "Hallo\n"; // liegt auf dem User-Stack
  int ret;

  __asm__ volatile("int $0x80"
                   : "=a"(ret)
                   : "a"(1),               // Syscall-Nummer (register eax)
                     "b"(1),               // fd = stdout (register ebx)
                     "c"(text),            // buf (register ecx)
                     "d"(sizeof(text) - 1) // len ohne Nullbyte (register edx)
                   : "memory");
  (void)ret;

  for (;;)
    ;
}

void enter_usermode_init(void) {
  uint32_t entry = (uint32_t)test_funktion;
  uint32_t code_page = entry & ~0xFFFu;

  if (!page_set_user(code_page)) {
    for (;;)
      __asm__ volatile("cli; hlt");
  }
  __asm__ volatile("invlpg (%0)" : : "r"(code_page) : "memory");

  uint32_t stack_page =
      (uint32_t)vmm_page(1, PAGE_PRESENT | PAGE_RW | PAGE_USER);

  uint32_t user_stack = stack_page + 4096;

  enter_usermode(entry, user_stack);
}
