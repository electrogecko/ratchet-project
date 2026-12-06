/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef float f32;

extern f32 vaFastSinf_Metropolis(f32 x);
extern f32 vaFastCosf_Metropolis(f32 x);
extern void quatSineHalfAngle_Metropolis(f32 *q, void *axis, f32 angle);
extern void vecRotateByQuatVector_Metropolis(void *dst, void *src, f32 *q);
extern f32 angleAddWrapPi_Metropolis(f32 a, f32 b);

void playerUpdateSineMotionBasis3_Metropolis(u8 *moby, f32 *a, f32 *b, f32 amp, f32 da, f32 db) {
    f32 q[4];

    quatSineHalfAngle_Metropolis(q, moby + 0xC0, amp * vaFastSinf_Metropolis(*a) * vaFastSinf_Metropolis(*b));
    vecRotateByQuatVector_Metropolis(moby + 0xD0, moby + 0xD0, q);
    vecRotateByQuatVector_Metropolis(moby + 0xE0, moby + 0xE0, q);
    quatSineHalfAngle_Metropolis(q, moby + 0xD0, amp * vaFastSinf_Metropolis(*a) * vaFastCosf_Metropolis(*b));
    vecRotateByQuatVector_Metropolis(moby + 0xC0, moby + 0xC0, q);
    vecRotateByQuatVector_Metropolis(moby + 0xE0, moby + 0xE0, q);
    *a = angleAddWrapPi_Metropolis(*a, da);
    *b = angleAddWrapPi_Metropolis(*b, db);
}
