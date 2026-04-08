#include "types.h"
#include "vga.h"

#define PAGE_PRESENT    (1 << 0)
#define PAGE_WRITABLE   (1 << 1)
#define PAGE_HUGE       (1 << 7)   // PS bit — huge page 2 Mo dans PD

typedef struct {
    uint32_t lo;
    uint32_t hi;
} __attribute__((packed, aligned(8))) pte_t;

__attribute__((aligned(4096))) static pte_t pml4[512];
__attribute__((aligned(4096))) static pte_t pdpt[512];
__attribute__((aligned(4096))) static pte_t pd[512];

void setup_paging(void)
{
    for (int i = 0; i < 512; i++) {
        pml4[i].lo = 0; pml4[i].hi = 0;
        pdpt[i].lo = 0; pdpt[i].hi = 0;
        pd[i].lo   = 0; pd[i].hi   = 0;
    }

    pml4[0].lo = (uint32_t)pdpt | PAGE_PRESENT | PAGE_WRITABLE;
    pml4[0].hi = 0;

    pdpt[0].lo = (uint32_t)pd | PAGE_PRESENT | PAGE_WRITABLE;
    pdpt[0].hi = 0;

    pd[0].lo = 0x000000 | PAGE_PRESENT | PAGE_WRITABLE | PAGE_HUGE;
    pd[0].hi = 0;

    pd[1].lo = 0x200000 | PAGE_PRESENT | PAGE_WRITABLE | PAGE_HUGE;
    pd[1].hi = 0;

    __asm__ volatile (
        "mov %0, %%cr3"
        :: "r"((uint32_t)pml4)
        : "memory"
    );
}

// #define EFER_MSR    0xC0000080
// #define EFER_LME    (1 << 8)

// void enable_efer_lme(void)
// {
//     uint32_t lo, hi;
//     __asm__ volatile ("rdmsr" : "=a"(lo), "=d"(hi) : "c"(0xC0000080));
//     lo |= (1 << 8);
//     __asm__ volatile ("wrmsr" :: "c"(0xC0000080), "a"(lo), "d"(hi));

//     // vérifier
//     __asm__ volatile ("rdmsr" : "=a"(lo), "=d"(hi) : "c"(0xC0000080));
// }

// void enable_paging(void)
// {
//     uint32_t cr0;
//     __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));

//     // tout le debug AVANT d'activer PG
//     cr0 |= (1u << 31);
//     cr0 |= (1u << 5);
//     cr0 &= ~(1u << 2);
//     cr0 &= ~(1u << 1);

//     // activation — plus rien après sauf le far jump
//     __asm__ volatile ("mov %0, %%cr0" :: "r"(cr0) : "memory");
// }