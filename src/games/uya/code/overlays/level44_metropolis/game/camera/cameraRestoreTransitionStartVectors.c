/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[2];
    u8 active;
    u8 pad2[0x4D];
    u128 s0;
    u128 s1;
    u8 pad3[0x50];
    u128 c0;
    u128 c1;
    u8 pad4[0x460 - 0xE0];
} CamTrans;

extern u8 D_24A2E0[];

void cameraRestoreTransitionStartVectors_Metropolis(s32 idx) {
    CamTrans *t = (CamTrans *)(idx * 0x460 + D_24A2E0);
    if (t->active != 0) {
        t->s0 = t->c0;
        t->s1 = t->c1;
    }
}
