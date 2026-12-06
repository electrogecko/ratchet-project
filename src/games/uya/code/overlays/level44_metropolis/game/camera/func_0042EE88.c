/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct CamSlot {
    u8 pad00[0x50];
    u8 *f50;
    u8 pad54[0x40c];
} CamSlot;

extern CamSlot g_playerCameraBlocks[];

void func_0042EE88(s32 playerIndex, f32 f12, f32 f13, f32 f14)
{
    CamSlot *slot = &g_playerCameraBlocks[playerIndex];
    u8 *f50 = slot->f50;

    if (*(s16 *)(f50 + 0x86) == 0) {
        u8 *sub = *(u8 **)(f50 + 0x70) + 0x20;
        f32 deg2rad = 0.01745329238474369f;
        f32 inv3600 = 0.00027777778450399637f;

        *(f32 *)(sub + 0x2c) = f12;
        *(f32 *)(sub + 0x34) = (f13 * deg2rad) * inv3600;
        *(f32 *)(sub + 0x38) = (f14 * deg2rad) * inv3600;
    }
}
