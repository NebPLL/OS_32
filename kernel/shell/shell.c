#include "kernel/io.h"
#include "kernel/printk.h"
#include "kernel/timer.h"
#include "kernel/tty.h"
#include <kernel/keyboard.h>
#include <kernel/shell.h>
#include <programs/pong.h>

#include <lib/string.h>
#include <stddef.h>

#define INPUT_BUF_MAX_SIZE 512

char input_buf[INPUT_BUF_MAX_SIZE];
int input_buf_index = 0;

void parse_shell(char *input) {
  printk("\n");

  if (strcmp(input, "\0") == 0) {
    return;
  } else if (strcmp(input, "clear") == 0) {
    clear_tty();
    return;
  } else if (strcmp(input, "reboot") == 0) {
    while (inb(0x64) & 0x2) {
    }
    outb(0x64, 0xFE);
  } else if (strcmp(input, "help") == 0) {
    printk("Available commands: \n");
    printk("clear\n");
    printk("reboot\n");
  } else if (strcmp(input, "pong") == 0) {
    disable_cursor();
    exec_pong();
    enable_cursor();
  } else {
    printk("Command not found\n");
  }
}

void shell_exec() {
  for (;;) {
    printk("$ ");

    for (;;) {
      char pressed_key = get_pressed_key();

      if (input_buf_index >= INPUT_BUF_MAX_SIZE - 1 && pressed_key != '\b' &&
          pressed_key != '\n') {
        continue;
      }

      if (pressed_key == '\b' && input_buf_index > 0) {
        input_buf[--input_buf_index] = 0;
        printk("\b");
      }

      if (pressed_key == '\n') {
        input_buf[input_buf_index] = '\0';
        parse_shell(input_buf);

        for (int i = 0; i <= input_buf_index; i++) {
          input_buf[i] = 0;
        }

        input_buf_index = 0;

        break;
      }

      if (pressed_key != '\0' && pressed_key != '\b') {
        printk("%c", pressed_key);
        input_buf[input_buf_index++] = pressed_key;
      }
    }
  }
}
