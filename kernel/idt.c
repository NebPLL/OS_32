#include "kernel/paging.h"
#include "kernel/syscalls.h"
#include <kernel/idt.h>
#include <kernel/panic.h>
#include <kernel/pic.h>
#include <kernel/printk.h>
#include <stdint.h>

struct idtr {
  uint16_t size;
  uint32_t offset;
} __attribute__((packed));

struct idt_entry {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t zero;
  uint8_t attribute;
  uint16_t offset_high;
} __attribute__((packed));

extern uint32_t isr_table[49];

static struct idt_entry idt[256];
static struct idtr idtp;

static const char *exception_names[32] = {"Division By Zero",
                                          "Debug",
                                          "Non Maskable Interrupt",
                                          "Breakpoint",
                                          "Overflow",
                                          "Bound Range Exceeded",
                                          "Invalid Opcode",
                                          "Device Not Available",
                                          "Double Fault",
                                          "Coprocessor Segment Overrun",
                                          "Invalid TSS",
                                          "Segment Not Present",
                                          "Stack-Segment Fault",
                                          "General Protection Fault",
                                          "Page Fault",
                                          "Reserved",
                                          "x87 Floating-Point",
                                          "Alignment Check",
                                          "Machine Check",
                                          "SIMD Floating-Point",
                                          "Virtualization",
                                          "Control Protection",
                                          "Reserved",
                                          "Reserved",
                                          "Reserved",
                                          "Reserved",
                                          "Reserved",
                                          "Reserved",
                                          "Hypervisor Injection",
                                          "VMM Communication",
                                          "Security",
                                          "Reserved"};

void set_idt_entry(uint8_t Verktornumber, uint32_t Handleraddress,
                   uint8_t attribute) {
  idt[Verktornumber] = (struct idt_entry){.offset_low = Handleraddress & 0xFFFF,
                                          .offset_high = Handleraddress >> 16,
                                          .selector = 0x08,
                                          .zero = 0,
                                          .attribute = attribute};
}

void idt_init(void) {
  for (int i = 0; i < 48; i++)
    set_idt_entry(i, isr_table[i], 0x8E);

  set_idt_entry(128, isr_table[48], 0xEE);
  idtp.size = sizeof(idt) - 1;
  idtp.offset = (uint32_t)&idt;
  __asm__ volatile("lidt %0" : : "m"(idtp));
}

void isr_handler(struct registers *r) {
  if (r->int_no == 128) {
    syscall_handler(r);
    return;
  }

  if (r->int_no < 32) {
    if (r->int_no == 14) {
      page_fault_handler(r);
      return;
    } else {
      printk("Exception: %s\n", exception_names[r->int_no]);
    }
  } else if (r->int_no < 48 && r->int_no > 31) {
    pic_acknowledge(r->int_no);
    return;
  } else
    panic("Unknown interrupt %d\n", r->int_no);
  if (r->int_no == 3)
    return;

  panic("Unhandled exception at EIP 0x%x, error code 0x%x\n", r->eip,
        r->err_code);
}
