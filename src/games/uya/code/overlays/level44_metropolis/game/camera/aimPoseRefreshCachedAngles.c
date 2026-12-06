/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

extern f32 vecLength3_Metropolis(void *v);
extern f32 vaFastArcTan_Metropolis(f32 y, f32 x);

void aimPoseRefreshCachedAngles_Metropolis(u8 *pose) {
    if ((*(u16 *)(pose + 0xE0) & 2) == 0) {
        *(u16 *)(pose + 0xE0) |= 2;
        *(f32 *)(pose + 0x60) = -vaFastArcTan_Metropolis(vecLength3_Metropolis(pose + 0xF0), *(f32 *)(pose + 0xF8));
        *(f32 *)(pose + 0x40) = vaFastArcTan_Metropolis(*(f32 *)(pose + 0xF0), *(f32 *)(pose + 0xF4));
    }
}
