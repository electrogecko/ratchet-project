/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 u0;
    s32 u4;
    u8 pad[0xA430 - 8];
} EffRec;

extern EffRec D_3A1980[];

s32 mobyValidateOClassEffectHandle_Metropolis(s32 handle, s32 idx) {
    return D_3A1980[idx].u4 == handle;
}
