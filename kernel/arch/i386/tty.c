#include "kernel/io.h"
#include <kernel/tty.h>

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg) {
  return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
  return (uint16_t)uc | (uint16_t)color << 8;
}

size_t strlen(const char *str) {
  size_t len = 0;
  while (str[len])
    len++;
  return len;
}

#define VGA_MEMORY 0xB8000

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t *terminal_buffer = (uint16_t *)VGA_MEMORY;

void update_cursor(int x, int y) {
  uint16_t pos = y * VGA_WIDTH + x;

  outb(0x3D4, 0x0F);
  outb(0x3D5, (uint8_t)(pos & 0xFF));
  outb(0x3D4, 0x0E);
  outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void enable_cursor() {
  uint16_t pos = terminal_row * VGA_WIDTH + terminal_column;

  outb(0x3D4, 0x0A);
  outb(0x3D5, (inb(0x3D5) & 0xC0) | 14);

  outb(0x3D4, 0x0B);
  outb(0x3D5, (inb(0x3D5) & 0xE0) | 15);

  outb(0x3D4, 0x0F);
  outb(0x3D5, (uint8_t)(pos & 0xFF));

  outb(0x3D4, 0x0E);
  outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void disable_cursor() {
  outb(0x3D4, 0x0A);
  outb(0x3D5, 0x20);
}

void terminal_initialize(void) {
  terminal_row = 0;
  terminal_column = 0;
  terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

  for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      const size_t index = y * VGA_WIDTH + x;
      terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
  }
}

void terminal_setcolor(uint8_t color) { terminal_color = color; }

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
  const size_t index = y * VGA_WIDTH + x;
  terminal_buffer[index] = vga_entry(c, color);
}

char get_char(size_t x, size_t y) {
  const size_t index = y * VGA_WIDTH + x;
  return terminal_buffer[index] & 0xFF;
}

static void terminal_scroll(void) {
  for (size_t y = 1; y < VGA_HEIGHT; y++)
    for (size_t x = 0; x < VGA_WIDTH; x++)
      terminal_buffer[(y - 1) * VGA_WIDTH + x] =
          terminal_buffer[y * VGA_WIDTH + x];

  for (size_t x = 0; x < VGA_WIDTH; x++)
    terminal_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
        vga_entry(' ', terminal_color);
}

void terminal_newline(void) {
  terminal_column = 0;

  if (++terminal_row == VGA_HEIGHT) {

    terminal_scroll();
    terminal_row = VGA_HEIGHT - 1;
  }
}

void terminal_putchar(char c) {
  if (c == '\n') {
    terminal_newline();
  } else if (c == '\b') {
    if (terminal_column > 0) {
      terminal_column--;
    } else if (terminal_row > 0) {
      terminal_row--;
      terminal_column = VGA_WIDTH - 1;
    }
    terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
  } else {
    terminal_putentryat(c, terminal_color, terminal_column, terminal_row);

    if (++terminal_column == VGA_WIDTH) {
      terminal_newline();
    }
  }

  update_cursor(terminal_column, terminal_row);
}

void terminal_write(const char *data, size_t size) {
  for (size_t i = 0; i < size; i++)
    terminal_putchar(data[i]);
}

void terminal_writestring(const char *data) {
  terminal_write(data, strlen(data));
}

void clear_tty(void) {
  for (size_t i = 0; i < VGA_HEIGHT * VGA_WIDTH; i++) {
    terminal_buffer[i] = vga_entry(' ', terminal_color);
  }

  terminal_column = 0;
  terminal_row = 0;
  update_cursor(0, 0);
}
