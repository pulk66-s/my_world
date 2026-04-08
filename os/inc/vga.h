#ifndef __OS_VGA_H__
#define __OS_VGA_H__

#include "types.h"

#define VGA_WIDTH	80
#define VGA_HEIGHT	25
#define VGA_MEM 	0xB8000

typedef struct vga_s {
    void (*putc)(char c, vector2D_t at);
    void (*putstr)(const char *str, vector2D_t at);
    void (*putn)(int x, vector2D_t at);
    void (*puth)(uint32_t x, vector2D_t at);
    void (*clear)(void);
} vga_t;

vga_t init_vga(void);

#endif
