/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct CamSlot {
    u8 pad00[0x50];
    u8 *f50;
    u8 pad54[0x40c];
} CamSlot;

extern CamSlot g_playerCameraBlocks[];

s32 func_0042EC80(u8 *owner)
{
    CamSlot *slot = &g_playerCameraBlocks[*(s32 *)(owner + 0x94)];
    u8 *f50 = slot->f50;

    if (*(s16 *)(f50 + 0x86) != 0) {
        return -1;
    }
    f50 = *(u8 **)(f50 + 0x70);
    if (*(u8 **)(f50 + 0x260) == owner) {
        *(u8 **)(f50 + 0x260) = 0;
        return 1;
    }
    return 0;
}
