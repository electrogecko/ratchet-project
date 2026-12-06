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

extern u8 D_24A040[];

void cameraSetModeTargetRates_Metropolis(s32 idx, f32 f12, f32 f13) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    if (*(s16 *)(ctx + 0x86) == 0) {
        u8 *p = *(u8 **)(ctx + 0x70) + 0x60;
        if (f12 != 0.0f) {
            *(f32 *)(p + 0x104) = f12;
        }
        if (f13 != 0.0f) {
            *(f32 *)(p + 0x108) = f13;
        }
    }
}
