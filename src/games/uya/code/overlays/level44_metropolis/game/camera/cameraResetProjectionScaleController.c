/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef float f32;

typedef struct CamSlot {
    u8 pad00[0x420];
    f32 f420;
    f32 f424;
    f32 f428;
    f32 f42c;
    f32 f430;
    f32 f434;
    u8 f438;
    u8 f439;
    u8 pad43a[0x26];
} CamSlot;

extern CamSlot g_playerCameraBlocks[];
extern f32 D_00259A30;

f32 vaFastSinf_Metropolis(f32);
f32 vaFastCosf_Metropolis(f32);
void renderRefreshProjectionScalars_Metropolis(void);

void cameraResetProjectionScaleController_Metropolis(s32 playerIndex)
{
    CamSlot *slot = &g_playerCameraBlocks[playerIndex];
    f32 s, c;

    slot->f439 = 0;
    slot->f424 = 1.1100293397903442f;
    slot->f428 = 1.1100293397903442f;
    s = vaFastSinf_Metropolis(0.5550146698951721f);
    c = vaFastCosf_Metropolis(0.5550146698951721f);
    D_00259A30 = s / c;
    renderRefreshProjectionScalars_Metropolis();
    slot->f42c = 0.005f;
    slot->f430 = 0.2f;
    slot->f420 = 0.0f;
    slot->f434 = 0.0f;
}
