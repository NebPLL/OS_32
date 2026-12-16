#ifndef TTY_H
#define TTY_H

void terminal_putchar(char c);
void terminal_writestring(const char *data);

void terminal_initialize(void);

void clear_tty(void);

#endif
