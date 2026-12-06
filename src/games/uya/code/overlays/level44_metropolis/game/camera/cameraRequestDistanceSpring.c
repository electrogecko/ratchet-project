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

void cameraRequestDistanceSpring_Metropolis(s32 idx, s32 both, f32 f12, f32 f13) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    if (*(s16 *)(ctx + 0x86) == 0) {
        u8 *p = *(u8 **)(ctx + 0x70) + 0x180;
        *(s16 *)(p + 0x3C) = 1;
        *(f32 *)(p + 0x48) = f13;
        *(f32 *)(p + 0x40) = f12;
        if (both != 0) {
            *(f32 *)(p + 0x58) = f12;
        }
    }
}
