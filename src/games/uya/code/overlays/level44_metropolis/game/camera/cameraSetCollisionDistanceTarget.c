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

void cameraSetCollisionDistanceTarget_Metropolis(s32 idx, f32 val) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    if (*(s16 *)(ctx + 0x86) == 0) {
        *(f32 *)(*(u8 **)(ctx + 0x70) + 0x204) = val;
    }
}
