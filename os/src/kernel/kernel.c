#include <stdint.h>

// ── VGA text mode ─────────────────────────────────────────────────
#define VGA_BASE    ((volatile uint16_t *)0xB8000)
#define VGA_COLS    80
#define VGA_ROWS    25
#define COLOR_OK    0x0A00   // vert
#define COLOR_ERR   0x0C00   // rouge
#define COLOR_INFO  0x0F00   // blanc

static int vga_col = 0;
static int vga_row = 0;

static void vga_clear(void)
{
    for (int i = 0; i < VGA_COLS * VGA_ROWS; i++)
        VGA_BASE[i] = COLOR_INFO | ' ';
    vga_col = 0;
    vga_row = 0;
}

static void vga_putchar(char c)
{
    if (c == '\n') {
        vga_col = 0;
        vga_row++;
        return;
    }
    VGA_BASE[vga_row * VGA_COLS + vga_col] = COLOR_INFO | c;
    vga_col++;
    if (vga_col >= VGA_COLS) {
        vga_col = 0;
        vga_row++;
    }
}

static void vga_print(const char *s)
{
    while (*s)
        vga_putchar(*s++);
}

static void vga_print_colored(const char *s, uint16_t color)
{
    while (*s) {
        VGA_BASE[vga_row * VGA_COLS + vga_col] = color | *s;
        vga_col++;
        s++;
    }
}

static void vga_print_ok(const char *s)
{
    vga_print("[ ");
    vga_print_colored("OK", COLOR_OK);
    vga_print(" ] ");
    vga_print(s);
    vga_print("\n");
}

static void vga_print_err(const char *s)
{
    vga_print("[ ");
    vga_print_colored("FAIL", COLOR_ERR);
    vga_print(" ] ");
    vga_print(s);
    vga_print("\n");
}

// ── Affichage hex ─────────────────────────────────────────────────
static void vga_print_hex64(uint64_t val)
{
    const char *hex = "0123456789ABCDEF";
    vga_print("0x");
    for (int i = 60; i >= 0; i -= 4)
        vga_putchar(hex[(val >> i) & 0xF]);
}

// ── Vérifications 64 bits ─────────────────────────────────────────

// 1. Taille des pointeurs
static int check_pointer_size(void)
{
    return sizeof(void *) == 8;
}

// 2. Registres 64 bits accessibles
static uint64_t check_registers(void)
{
    uint64_t val;
    __asm__ volatile (
        "mov $0xDEADBEEFCAFEBABE, %%rax\n"
        "mov %%rax, %0\n"
        : "=r"(val)
        :
        : "rax"
    );
    return val;
}

// 3. Lire EFER.LMA (Long Mode Active — bit 10)
static int check_efer_lma(void)
{
    uint32_t lo, hi;
    __asm__ volatile (
        "rdmsr"
        : "=a"(lo), "=d"(hi)
        : "c"(0xC0000080)   // EFER MSR
    );
    return (lo >> 10) & 1;
}

// 4. Lire CR0.PG (bit 31) — pagination active
static int check_paging(void)
{
    uint64_t cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r"(cr0));
    return (cr0 >> 31) & 1;
}

// 5. Lire CR4.PAE (bit 5)
static int check_pae(void)
{
    uint64_t cr4;
    __asm__ volatile ("mov %%cr4, %0" : "=r"(cr4));
    return (cr4 >> 5) & 1;
}

// 6. Vérifier CS — doit pointer vers un descripteur 64 bits
static uint16_t read_cs(void)
{
    uint16_t cs;
    __asm__ volatile ("mov %%cs, %0" : "=r"(cs));
    return cs;
}

// ── Kernel entry ──────────────────────────────────────────────────
void kmain(void)
{
    vga_clear();
    vga_print("=== kernel 64 bits ===\n\n");

    // // 1. taille des pointeurs
    // if (check_pointer_size())
    //     vga_print_ok("sizeof(void*) == 8");
    // else
    //     vga_print_err("sizeof(void*) != 8 — pas en 64 bits !");

    // // 2. registres 64 bits
    // uint64_t reg_val = check_registers();
    // if (reg_val == 0xDEADBEEFCAFEBABEULL)
    //     vga_print_ok("registres 64 bits (RAX) operationnels");
    // else
    //     vga_print_err("registres 64 bits KO");

    // // 3. EFER.LMA
    // if (check_efer_lma())
    //     vga_print_ok("EFER.LMA = 1 — long mode active");
    // else
    //     vga_print_err("EFER.LMA = 0 — long mode inactif !");

    // // 4. pagination
    // if (check_paging())
    //     vga_print_ok("CR0.PG = 1 — pagination active");
    // else
    //     vga_print_err("CR0.PG = 0 — pagination inactive !");

    // // 5. PAE
    // if (check_pae())
    //     vga_print_ok("CR4.PAE = 1 — PAE active");
    // else
    //     vga_print_err("CR4.PAE = 0 — PAE inactive !");

    // // 6. CS selector
    // uint16_t cs = read_cs();
    // vga_print("[ .. ] CS selector = ");
    // vga_print_hex64(cs);
    // vga_print("\n");

    // // 7. adresse de kmain lui-meme
    // vga_print("[ .. ] kmain @ ");
    // vga_print_hex64((uint64_t)(uintptr_t)kmain);
    // vga_print("\n");

    // vga_print("\n");

    // // résumé
    // if (check_pointer_size() &&
    //     check_registers() == 0xDEADBEEFCAFEBABEULL &&
    //     check_efer_lma()  &&
    //     check_paging()    &&
    //     check_pae())
    // {
    //     vga_print_colored("tout est ok — kernel 64 bits operationnel\n", COLOR_OK);
    // }
    // else
    // {
    //     vga_print_colored("echec — verifier le passage en long mode\n", COLOR_ERR);
    // }

    for (;;);
}
