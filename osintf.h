#ifndef OSINTF_H
#define OSINTF_H
#include <stdint.h>

void cb_delay(unsigned int ms);
void cb_delay_us(unsigned long microseconds);
void cb_srand(uint32_t seed);
uint32_t cb_rand(void);

#endif
