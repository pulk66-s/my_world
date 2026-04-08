#include "gdt.h"

static gdt_entry_t gdt64[5] = {
    // 0x00 — null descriptor
    { 0, 0, 0, 0x00, 0x00, 0 },

    // 0x08 — code 32 bits (pour le passage PM, si besoin)
    { 0xFFFF, 0x0000, 0x00, 0x9A, 0xCF, 0x00 },

    // 0x10 — data 32 bits
    { 0xFFFF, 0x0000, 0x00, 0x92, 0xCF, 0x00 },

    // 0x18 — code 64 bits  ← L=1 dans flags : 0xAF
    { 0xFFFF, 0x0000, 0x00, 0x9A, 0xAF, 0x00 },

    // 0x20 — data 64 bits
    { 0xFFFF, 0x0000, 0x00, 0x92, 0xAF, 0x00 },
};

static gdt_descriptor_t gdt_descriptor = {0};

void load_gdt(void)
{
    // Initializing when running the function so it's done at the runtime and not the compile time 
    gdt_descriptor.size = sizeof(gdt64) - 1;
    gdt_descriptor.gdt_ptr = (uint64_t)gdt64;
    __asm__ volatile (
        "lgdt %0\n"
        :: "m"(gdt_descriptor)
        : "memory"
    );
}
