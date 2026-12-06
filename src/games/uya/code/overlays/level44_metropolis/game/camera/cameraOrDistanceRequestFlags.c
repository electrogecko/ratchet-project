/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad[0x50];
    u8 *ctx;
    u8 pad2[0x460 - 0x54];
} CamSlot;

extern u8 D_24A040[];

void cameraOrDistanceRequestFlags_Metropolis(s32 idx, s32 flags) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    if (*(s16 *)(ctx + 0x86) == 0) {
        u8 *p = *(u8 **)(ctx + 0x70) + 0x1E0;
        if (flags == -1) {
            *(u32 *)(p + 0x10) |= 3;
        } else {
            *(u32 *)(p + 0x10) |= flags;
        }
    }
}
