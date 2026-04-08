#ifndef __OS_TYPES_H__
#define __OS_TYPES_H__

#define INT32_SIZE	10

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef unsigned long size_t;

typedef struct vector2D_s {
    int x;
    int y;
} vector2D_t;

#endif
