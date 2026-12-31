#ifndef UYA_METROPOLIS_CHUNK_H
#define UYA_METROPOLIS_CHUNK_H

typedef unsigned char u8;
typedef struct {
    float velocity[4], direction[4], center[3], radius;
    float *points;
    short timer, bangle;
    float bounce, drag;
    float friction, maxAngle, gravity, minAngle;
    int reserved, mask;
    u8 count, pad[3], mode, type, soundId;
} ChunkState;

#endif
