/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x50];
    u8 *ctx;
    u8 pad2[0x460 - 0x54];
} CamSlot;

extern u8 D_24A040[];
extern u8 *cameraFindPlayerContextByMode_Metropolis(s32, s32);

void cameraSetScriptedModeStartVector_Metropolis(s32 idx, u128 *vec) {
    u8 *ctx = ((CamSlot *)(idx * 0x460 + D_24A040))->ctx;
    ctx = (*(s16 *)(ctx + 0x86) == 5) ? ctx : cameraFindPlayerContextByMode_Metropolis(idx, 5);
    *(u128 *)(*(u8 **)(ctx + 0x70) + 0x80) = *vec;
}
