#include "vga.h"

void stage2(void)
{
    vga_t vga = init_vga();
    vector2D_t at = {0, 0};
    const char *str = "Hello World from VGA";

    vga.clear();
    vga.putc('X', at);
    at.y++;
    vga.putstr(str, at);
    at.y++;
    vga.putn(1234, at);
    at.y++;
    vga.puth(0xABC123, at);
    for (;;);
}
