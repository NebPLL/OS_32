#include "kernel/io.h"
#include "kernel/printk.h"
#include <kernel/timer.h>
#include <stdint.h>

volatile uint32_t timer = 0;

void setup_timer() {
  outb(0x43, 0x36);
  outb(0x40, 0xA9);
  outb(0x40, 0x04);
}

void tick_timer() { timer++; }

uint32_t get_timer() { return timer; }

void sleep(uint32_t milliseconds) {
  uint32_t start_time = timer;

  while (timer - start_time < milliseconds) {
    asm volatile("hlt");
  }
}
