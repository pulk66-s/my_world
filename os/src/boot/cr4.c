#include "types.h"

void enable_pae(void)
{
    uint32_t cr4;
    __asm__ volatile ("mov %%cr4, %0" : "=r"(cr4));

    cr4 |= (1 << 5);
    __asm__ volatile ("mov %0, %%cr4" :: "r"(cr4));

    __asm__ volatile ("mov %%cr4, %0" : "=r"(cr4));
}