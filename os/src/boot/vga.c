#include "vga.h"
#include "string.h"

static uint8_t *vmem = (uint8_t *)VGA_MEM;

static int flat_coord(vector2D_t at)
{
    return (at.y * VGA_WIDTH + at.x) * 2;
}

static inline void putc(char c, vector2D_t at)
{
    int coord = flat_coord(at);

    vmem[coord] = c;
    vmem[coord + 1] = 0x0F;
}

static inline void putstr(const char *str, vector2D_t at)
{
    int c = flat_coord(at);

    for (int i = 0; str[i]; i++, c += 2) {
        vmem[c] = str[i];
        vmem[c + 1] = 0x0F;
    }
}

static void putn(int x, vector2D_t at)
{
    char s[INT32_SIZE] = {0};

    if (x < 0) {
        putc('-', at);
        at.x++;
        x *= -1;
    }
    itoa(x, s);
    putstr(s, at);
}

static void puth(int x, vector2D_t at)
{
    const char *hex = "0123456789ABCDEF";
    char s[8] = {0}; // 8 is the max hex size when dealing with 32 bits int
    int d = 0;
    int i = 0;

    putstr("0x", at);
    at.x += 2;
    while (x > 0) {
        d = x % 16;
        x /= 16;
        s[i++] = hex[d];
    }
    revstr(s);
    putstr(s, at);
}

static inline void clear(void)
{
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT * 2; i++) {
        vmem[i] = 0;
    }
}

vga_t init_vga(void)
{
    return (vga_t) {
        .putc = putc,
        .putstr = putstr,
        .putn = putn,
        .puth = puth,
        .clear = clear
    };
}

