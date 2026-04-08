#include "types.h"
#include "vga.h"
#include "gdt.h"
#include "cr4.h"
#include "paging.h"
#include "ata.h"

#define KERNEL_ELF_LBA  42
#define KERNEL_ELF_DST  0x100000
#define KERNEL_ELF_SECTORS 128

typedef struct {
    uint8_t  ident[16];
    uint16_t type;
    uint16_t machine;
    uint32_t version;
    uint32_t entry_lo;      // entry bas 32 bits
    uint32_t entry_hi;      // entry haut 32 bits
    uint32_t phoff_lo;      // phoff bas 32 bits
    uint32_t phoff_hi;
    uint32_t shoff_lo;
    uint32_t shoff_hi;
    uint32_t flags;
    uint16_t ehsize;
    uint16_t phentsize;
    uint16_t phnum;
    uint16_t shentsize;
    uint16_t shnum;
    uint16_t shstrndx;
} __attribute__((packed)) elf64_hdr_t;

typedef struct {
    uint32_t type;
    uint32_t flags;
    uint32_t offset_lo;
    uint32_t offset_hi;
    uint32_t vaddr_lo;
    uint32_t vaddr_hi;
    uint32_t paddr_lo;
    uint32_t paddr_hi;
    uint32_t filesz_lo;
    uint32_t filesz_hi;
    uint32_t memsz_lo;
    uint32_t memsz_hi;
    uint32_t align_lo;
    uint32_t align_hi;
} __attribute__((packed)) elf64_phdr_t;

// boot_stage2.c
uint32_t kernel_entry = 0;
extern void __attribute__((noreturn)) long_mode_trampoline(uint32_t entry);

int parse_elf64(void *elf_buf)
{
    elf64_hdr_t *hdr = (elf64_hdr_t *)elf_buf;

    if (hdr->ident[0] != 0x7F || hdr->ident[1] != 'E' ||
        hdr->ident[2] != 'L'  || hdr->ident[3] != 'F')
        return 0;

    // 2 = ELF64, 1 = little-endian
    if (hdr->ident[4] != 2 || hdr->ident[5] != 1)
        return 0;

    uint32_t phoff = hdr->phoff_lo;
    uint16_t phnum = hdr->phnum;

    elf64_phdr_t *phdrs = (elf64_phdr_t *)((uint8_t *)elf_buf + phoff);

    for (int i = 0; i < phnum; i++) {
        if (phdrs[i].type != 1)   // PT_LOAD
            continue;

        if (phdrs[i].memsz_lo < phdrs[i].filesz_lo)
            return 0;

        uint8_t *src = (uint8_t *)elf_buf + phdrs[i].offset_lo;
        // Prefer physical address when present, fallback to vaddr.
        uint32_t seg_dst = phdrs[i].paddr_lo ? phdrs[i].paddr_lo : phdrs[i].vaddr_lo;
        uint8_t *dst = (uint8_t *)seg_dst;

        for (uint32_t j = 0; j < phdrs[i].filesz_lo; j++)
            dst[j] = src[j];

        for (uint32_t j = phdrs[i].filesz_lo; j < phdrs[i].memsz_lo; j++)
            dst[j] = 0;
    }

    kernel_entry = hdr->entry_lo;
    return 1;
}

void stage2(void)
{
    vga_t vga = init_vga();
    vga.clear();

    ata_read(KERNEL_ELF_LBA, KERNEL_ELF_SECTORS, (void *)KERNEL_ELF_DST);
    if (!parse_elf64((void *)KERNEL_ELF_DST))
        for (;;);

    load_gdt();
    setup_paging();         // construit PML4 + charge CR3

    long_mode_trampoline(kernel_entry);  // tout le reste ici
    for (;;);
}