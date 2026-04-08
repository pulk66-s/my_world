#include <stdint.h>

typedef struct {
    uint8_t  ident[16];
    uint16_t type;
    uint16_t machine;
    uint32_t version;
    uint64_t entry;      // ← point d'entrée
    uint64_t phoff;      // offset table program headers
    uint64_t shoff;
    uint32_t flags;
    uint16_t ehsize;
    uint16_t phentsize;
    uint16_t phnum;      // nombre de program headers
    uint16_t shentsize;
    uint16_t shnum;
    uint16_t shstrndx;
} __attribute__((packed)) elf64_hdr_t;

typedef struct {
    uint32_t type;       // PT_LOAD = 1
    uint32_t flags;
    uint64_t offset;     // offset dans le fichier
    uint64_t vaddr;      // adresse virtuelle destination
    uint64_t paddr;
    uint64_t filesz;     // taille dans le fichier
    uint64_t memsz;      // taille en mémoire (>= filesz, diff = .bss)
    uint64_t align;
} __attribute__((packed)) elf64_phdr_t;

void parse_and_jump_elf(void *elf_buf)
{
    elf64_hdr_t *hdr = (elf64_hdr_t *)elf_buf;

    // vérifier magic
    if (hdr->ident[0] != 0x7F || hdr->ident[1] != 'E' ||
        hdr->ident[2] != 'L'  || hdr->ident[3] != 'F')
        return;

    elf64_phdr_t *phdrs = (elf64_phdr_t *)((uint8_t *)elf_buf + hdr->phoff);

    for (int i = 0; i < hdr->phnum; i++) {
        if (phdrs[i].type != 1)   // PT_LOAD
            continue;

        uint8_t *src = (uint8_t *)elf_buf  + phdrs[i].offset;
        uint8_t *dst = (uint8_t *)phdrs[i].vaddr;

        // copier filesz octets
        for (uint64_t j = 0; j < phdrs[i].filesz; j++)
            dst[j] = src[j];

        // zéroiser le .bss (memsz - filesz)
        for (uint64_t j = phdrs[i].filesz; j < phdrs[i].memsz; j++)
            dst[j] = 0;
    }

    // sauter au point d'entrée
    ((void (*)(void))hdr->entry)();
}
