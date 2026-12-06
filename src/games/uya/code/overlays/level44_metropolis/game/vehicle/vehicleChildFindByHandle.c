/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern s32 D_001DAAE8;
extern u8 D_333EC0[][0x340];

u8 *vehicleChildFindByHandle_Metropolis(s32 handle) {
    s32 i;
    for (i = 0; i < D_001DAAE8; i++) {
        if (*(s32 *)D_333EC0[i] == handle) {
            return D_333EC0[i];
        }
    }
    return 0;
}
