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
extern u8 *cameraFindPlayerContextByMode_Metropolis(s32, s32);

void cameraSetScriptedModeBlendParams_Metropolis(s32 idx, f32 f12, f32 f13) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    u8 *p;
    ctx = (*(s16 *)(ctx + 0x86) == 5) ? ctx : cameraFindPlayerContextByMode_Metropolis(idx, 5);
    p = *(u8 **)(ctx + 0x70) + 0xE0;
    *(f32 *)(p + 0x44) = f12;
    *(f32 *)(p + 0x48) = f13;
}
