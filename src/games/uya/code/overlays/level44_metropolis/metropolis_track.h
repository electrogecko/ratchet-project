#ifndef UYA_METROPOLIS_TRACK_H
#define UYA_METROPOLIS_TRACK_H

typedef struct { // 0x1c
    /* 0x00 */ unsigned int handle;
    /* 0x04 */ short track;
    /* 0x06 */ short volume;
    /* 0x08 */ short flags;
    /* 0x0a */ short state;
    /* 0x0c */ int reserved;
    /* 0x10 */ short phase;
    /* 0x12 */ short pad;
    /* 0x14 */ int format;
    /* 0x18 */ int frequency;
} LoopSlot;

typedef struct { // 0xd8
    /* 0x00 */ unsigned char reserved[68];
    /* 0x44 */ LoopSlot loop;
    /* 0x60 */ unsigned char gap[92];
    /* 0xbc */ LoopSlot transition;
} TrackState;

typedef struct { // 0x08
    /* 0x00 */ int offset;
    /* 0x04 */ int size;
} TrackEntry;

typedef struct { // 0x9218
    /* 0x0000 */ unsigned char reserved[31236];
    /* 0x7a04 */ int base;
    /* 0x7a08 */ TrackEntry tracks[770];
} TrackTable;

extern TrackState D_002257E0;
extern TrackTable D_001F0B80;
extern void func_194858(long, long, int, int, int, int, int, int, int, int,
                        void (*)(int, unsigned long), unsigned long);

#endif
