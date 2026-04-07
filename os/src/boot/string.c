#include "string.h"

inline size_t strlen(const char *str)
{
    size_t l = 0;

    for (; str[l] != 0; l++);
    return l;
}

inline void revstr(char *str)
{
    size_t e = strlen(str) - 1;
    char tmp = 0;

    for (size_t s = 0; s < e; s++, e--) {
        tmp = str[s];
        str[s] = str[e];
        str[e] = tmp;
    }
}

/**
 * buff must be big enough
 */
inline void itoa(int x, char *buff)
{
    int d = 0;
    int i = 0;

    while (x > 0) {
        d = x % 10;
        x /= 10;
        buff[i++] = d + '0';
    }
    revstr(buff);
}
