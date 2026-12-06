/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef float f32;

typedef struct {
    s32 f0;
    s32 f4;
    f32 f8;
    s32 fc;
    void *f10;
} CamPulse;

typedef struct {
    u8 pad00[0x3f0];
    CamPulse pulse;
    u8 pad404[0x5c];
} CamSlot;

extern CamSlot g_playerCameraBlocks[];

void cameraApplyQueuedHeightOffsetPulse_Metropolis(void);

void cameraQueueHeightOffsetPulse_Metropolis(s32 playerIndex)
{
    CamSlot *slot = &g_playerCameraBlocks[playerIndex];
    CamPulse *p = &slot->pulse;
    f32 t = 10000.0f;

    p->f4 = 0;
    slot->pulse.f0 = 0;
    p->f10 = (void *)cameraApplyQueuedHeightOffsetPulse_Metropolis;
    p->f8 = t;
    p->fc = 0;
}
