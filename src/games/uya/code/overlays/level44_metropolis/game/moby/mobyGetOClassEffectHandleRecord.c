/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#define NULL 0

typedef struct {
    u32 u0;
    s32 u4;
    u8 pad[0x18];
    u8 u20[0xA430 - 0x20];
} EffRec;

extern EffRec D_3A1980[];

void *mobyGetOClassEffectHandleRecord_Metropolis(s32 handle, s32 idx) {
    if (D_3A1980[idx].u4 != handle) {
        return NULL;
    }
    return &D_3A1980[idx].u20;
}
