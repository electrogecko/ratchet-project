/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef float f32;

f32 playerSumGadgetRotationMatrixDifference_Metropolis(s32 a0, u8 *a1, u8 *a2) {
    f32 sum = 0.0f;
    s32 i, j;
    for (i = 0; i < 3; i++) {
        f32 *p2 = (f32 *)(a2 + (i << 4));
        f32 *p1 = (f32 *)(a1 + (i << 4));
        for (j = 2; j >= 0; j--) {
            f32 d = *p1++ - *p2++;
            sum += d;
        }
    }
    return sum;
}
