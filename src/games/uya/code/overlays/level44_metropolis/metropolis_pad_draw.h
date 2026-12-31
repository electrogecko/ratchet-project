#ifndef UYA_METROPOLIS_PAD_DRAW_H
#define UYA_METROPOLIS_PAD_DRAW_H

#include "metropolis_quadword.h"
#include "metropolis_effect_quad.h"

typedef struct { // 0x10
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0c */ float w;
} Point;

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0xf0
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ char pad1[72];
    /* 0x68 */ float *height;
    /* 0x6c */ char pad2[84];
    /* 0xc0 */ Vector matrix[3];
} Moby;

#endif
