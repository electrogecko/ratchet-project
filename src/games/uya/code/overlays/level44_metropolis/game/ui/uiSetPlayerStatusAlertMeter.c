/* shelf-compile-profile: sony991111_g8_o2_plain */

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
extern u8 D_001D7F40;
extern f32 D_1D7F48;
extern s32 D_1D7F58;
s32 *uiSetPlayerStatusAlertMeter_Metropolis(s32 arg0, s32 arg1, f32 fparg0) {
    f32 v = 1.0f - fparg0;
    f32 *p;
    *(&D_001D7F40 + arg1) = 1;
    p = &D_1D7F48 + arg1;
    *p = v;
    if (v > 1.0f) *p = 1.0f;
    if (*p < 0.0f) *p = 0.0f;
    *(&D_1D7F58 + arg1) = arg0;
    return &D_1D7F58 + arg1;
}
