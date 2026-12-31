#ifndef UYA_METROPOLIS_VISUAL_CLONE_H
#define UYA_METROPOLIS_VISUAL_CLONE_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    Vec positions[8], rotations[8];
    int opacities[4], delays[4];
    u8 *objects[4];
    float scale[4];
    short next, history;
    u8 *source;
    int count, active;
} CloneState;

#endif
