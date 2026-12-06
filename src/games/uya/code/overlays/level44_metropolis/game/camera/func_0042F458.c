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

void cameraUpdateForwardProjectionFromTarget_Metropolis(u8 *f50, f32 f13);

void func_0042F458(s32 playerIndex, f32 f12, f32 f13)
{
    CamSlot *slot = &g_playerCameraBlocks[playerIndex];
    u8 *f50 = slot->f50;

    if (*(s16 *)(f50 + 0x86) == 0) {
        *(f32 *)(*(u8 **)(f50 + 0x70) + 0x1f4) = f12;
        cameraUpdateForwardProjectionFromTarget_Metropolis(f50, f13);
    }
}
