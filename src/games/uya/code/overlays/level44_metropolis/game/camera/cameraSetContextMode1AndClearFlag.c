/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad[0x50];
    u8 *ctx;
    u8 pad2[0x460 - 0x54];
} CamSlot;

extern u8 D_24A040[];

void cameraSetContextMode1AndClearFlag_Metropolis(s32 idx) {
    CamSlot *s = (CamSlot *)(idx * 0x460 + D_24A040);
    *(s16 *)(s->ctx + 0x7E) = 1;
    *(u8 *)(s->ctx + 0x7D) = 0;
}
