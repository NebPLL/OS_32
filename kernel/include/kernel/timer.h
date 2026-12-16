#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void setup_timer();

void tick_timer();
uint32_t get_timer();
void sleep(uint32_t milliseconds);

#endif // !PANIC_H
