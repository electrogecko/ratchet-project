/* shelf-compile-profile: sony991111_g8_o2_plain */

typedef signed int s32;
typedef float f32;
extern f32 D_1D7F70;
extern s32 D_1D7F80;
void func_0049F7F8(s32 arg0, f32 fparg0) {
    f32 *p = &D_1D7F70 + arg0;
    f32 v = 1.0f - fparg0;
    *p = v;
    if (v > 1.0f) *p = 1.0f;
    if (*p < 0.0f) *p = 0.0f;
    *(&D_1D7F80 + arg0) = 2;
}
