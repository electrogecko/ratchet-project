// shelf-compile-profile: g8_quadframe_fpu2_sqrtonly_ps2eeas

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;

extern void mobyAnimGetBlendShapeRange_Metropolis(u8 *, int *, int *);
extern int func_0046AE50(u8 *, int);
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern u8 *mobyGetLinkedStateObjectValue_Metropolis(u8 *);
extern void mobySpawnInitFromSource_Metropolis(u8 *, u8 *);
extern void mobySetPackedColorRgb_Metropolis(u8 *, int);
extern void matrixFromEuler3x3_Metropolis(u8 *, u8 *);
extern void mobyRefreshTransformBoundsOnly_Metropolis(u8 *);
extern float vaFastSinf_Metropolis(float);
extern void randomScatterVectorSmall_Metropolis(float *, float, float);
extern void mobyAnimRefreshFramePointers_Metropolis(u8 *);
extern void mobyAnimTickMain_Metropolis(u8 *);
extern void chunkInit_Metropolis(u8 *, int, int, float *, float *, float, int, int);
extern void chunkMobyUpdate_Metropolis(u8 *);

u8 *chunkSpawn_Metropolis(u8 *source, int type, int cls, int bangle, UyaQuadword *pos, UyaQuadword *rot,
                         float *velocity, u8 sound, int timer, int unused, int size, float speed, float gravity)
{
    float axis[4] __attribute__((aligned(16)));
    int mask, other;
    u8 *obj, *linked;
    int color;
    float radius;

    /* Class 3291 bypasses the source bangle checks. */
    if (cls != 3291 && (type == 1 || type == 2)) {
        mobyAnimGetBlendShapeRange_Metropolis(source, &mask, &other);
        if ((((mask >> bangle) ^ 1) & 1))
            return 0;
        if (type == 2 && !func_0046AE50(source, bangle))
            return 0;
    }
    color = 0;
    obj = vaMobyCreateFunc_Metropolis(cls, size);
    linked = mobyGetLinkedStateObjectValue_Metropolis(source);
    if (linked)
        color = (-2147483647 - 1) | linked[6] << 16 | linked[5] << 8 | linked[4];
    if (obj) {
        mobySpawnInitFromSource_Metropolis(obj, source);
        if (color)
            mobySetPackedColorRgb_Metropolis(obj, color);
        *(UyaQuadword *)(obj + 16) = *pos;
        *(UyaQuadword *)(obj + 240) = *rot;
        matrixFromEuler3x3_Metropolis(obj + 192, obj + 240);
        if (source)
            *(float *)(obj + 44) = *(float *)(*(u8 **)(obj + 36) + 36) * (*(float *)(source + 44) / *(float *)(*(u8 **)(source + 36) + 36));
        mobyRefreshTransformBoundsOnly_Metropolis(obj);
        *(u16 *)(obj + 52) = (*(u16 *)(obj + 52) & 0xabdb) | 0x140;
        if (source) {
            if (*(u16 *)(source + 52) & 0x800)
                *(u16 *)(obj + 52) |= 0x800;
            if (source[126] & 0x80) {
                obj[126] |= 0x80;
                obj[126] &= 0x8f;
                obj[126] |= source[126] & 0x70;
            }
        }
        *(int *)(obj + 152) = 0;
        *(u8 **)(*(u8 **)(obj + 104) + 84) = source;

        /* Use half the rotation per frame to construct the spin quaternion. */
        radius = vaFastSinf_Metropolis(speed * 0.017453292f * (1.0f / 60.0f) * 0.5f);
        randomScatterVectorSmall_Metropolis(axis, radius, radius);
        __asm__("sqrt.s %0,%1" : "=f"(axis[3]) : "f"(1.0f - radius * radius));
        if (type == 1) {
            if (source) {
                obj[66] = source[67];
                obj[67] = source[67];
            }
            mobyAnimRefreshFramePointers_Metropolis(obj);
            *(int *)(obj + 72) = 0;
            *(int *)(obj + 68) = 0;
            mobyAnimTickMain_Metropolis(obj);
        }
        chunkInit_Metropolis(obj, type, bangle, velocity, axis, gravity, sound, timer);
        if ((*(u16 *)(obj + 124) & 0x8000) && (*(u16 *)(obj + 52) & 16))
            *(u16 *)(obj + 52) &= ~16;
        *(u16 *)(obj + 52) &= ~2;
        *(void (**)(u8 *))(obj + 100) = chunkMobyUpdate_Metropolis;
    }
    return obj;
}
