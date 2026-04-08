#ifndef __OS_GDT_H__
#define __OS_GDT_H__

#include "types.h"

typedef struct gdt_entry_s {
    uint16_t limit;
    uint16_t base_low;
    uint8_t base_mid;
    uint8_t access;
    uint8_t flags;
    uint8_t base_high;
} __attribute__((packed)) gdt_entry_t;

typedef struct gdt_descriptor_s {
    uint16_t size; // gdt size - 1
    uint32_t gdt_ptr;
} __attribute__((packed)) gdt_descriptor_t;

void load_gdt(void);

#endif
