/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad[0x3FC];
    f32 u3fc;
    u8 pad2[0x460 - 0x400];
} CamSlot;

extern u8 D_24A040[];
extern void cameraRequestHeightOffset_Metropolis(s32, s32, f32, f32);
extern void cameraQueuePerPlayerCallback_Metropolis(s32, void *);
extern void func_00432C80(void);

void cameraApplyQueuedHeightOffsetPulse_Metropolis(s32 idx) {
    f32 v = ((CamSlot *)(idx * 0x460 + D_24A040))->u3fc;
    if (v != 0.0f) {
        cameraRequestHeightOffset_Metropolis(idx, 1, v * 0.35f + 0.0f, 0.005f);
        cameraQueuePerPlayerCallback_Metropolis(idx, func_00432C80);
    }
}
