/* shelf-compile-profile: shared */
typedef unsigned char u8;
typedef int s32;
#define NULL 0

extern u8 D_1DC400;

void *effectTargetListEmitterResolveStateField_Metropolis(void *unused, s32 flag, s32 *out) {
    if (flag == 0) {
        *out = 4;
        return &D_1DC400;
    }
    return NULL;
}
