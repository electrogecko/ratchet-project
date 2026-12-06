/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad[0x50];
    u8 *ctx;
    u8 pad2[0x460 - 0x54];
} CamSlot;

typedef struct {
    u8 pad[0x70];
    u8 *p70;
    u8 pad2[0xB0 - 0x74];
} CamB0;

extern u8 D_24A040[];
extern u8 D_2536D0[];

void cameraRequestHeightOffset_Metropolis(s32 idx, s32 useOff, f32 f12, f32 f13) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    if (*(s16 *)(ctx + 0x86) == 0) {
        u8 *p = *(u8 **)(ctx + 0x70) + 0x60;
        *(s16 *)(p + 0xFA) = 1;
        *(f32 *)(p + 0xD8) = f13;
        if (useOff != 0) {
            *(f32 *)(p + 0xD4) = *(f32 *)(((CamB0 *)(idx * 0xB0 + D_2536D0))->p70 + 0x130) + f12;
        } else {
            *(f32 *)(p + 0xD4) = f12;
        }
    }
}
