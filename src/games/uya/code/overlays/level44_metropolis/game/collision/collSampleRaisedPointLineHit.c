/* shelf-compile-profile: opt_stack */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec { f32 x, y, z, w; };

extern f32 D_0025BA28[4];
extern s32 vaCollLineFix_Metropolis(struct Vec *, struct Vec *, s32, s32, s32);

f32 collSampleRaisedPointLineHit_Metropolis(struct Vec *pos, s32 flags, s32 a2, f32 height) {
    struct Vec v0;
    struct Vec v1;
    *(u128 *)&v1 = *(u128 *)pos;
    *(u128 *)&v0 = *(u128 *)pos;
    v1.z += height;
    v0.z = 0.01f;
    if (vaCollLineFix_Metropolis(&v1, &v0, flags | 2, a2, 0) != 0) {
        return D_0025BA28[0];
    }
    return 0.0f;
}
