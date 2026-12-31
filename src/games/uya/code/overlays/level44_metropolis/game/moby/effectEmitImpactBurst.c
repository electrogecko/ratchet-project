// shelf-compile-profile: g8_quadframe_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef void (*Emitter)(int, u8 **, int, int, int, float, float);

extern int D_00242B3C;
extern void mobyAnimGetBlendShapeRange_Metropolis(u8 *, int *, int *);
extern float randomAngleRadians_Metropolis(void);
extern float randomFloatRange_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecTransformByMatrix3_Metropolis(float *, float *, u8 *);
extern int randomIntRangeInclusive_Metropolis(int, int);
/* Place spin before sound in the source to schedule the independent EE float argument. */
extern u8 *spawnImpactChunk(u8 *, int, int, int, UyaQuadword *, UyaQuadword *,
    float *, float, u8, int, int, int, float) __asm__("chunkSpawn_Metropolis");
extern Emitter *mobyCallOClassHelper18Default_Metropolis(int, int);
extern void effectMultiTargetLinkCreateOClass1be6_Metropolis(int, u8 **, int, int, int, float);

void effectEmitImpactBurst_Metropolis(u8 *moby, int mask, float *offset, u8 sound, int timer, int extra, int emit, int effect,
    int link, int flags, float low, float high, float minZ, float maxZ, float gravity, float spin,
    float scale, float strength)
{
    u8 *chunks[16];
    float velocity[4] __attribute__((aligned(16)));
    int first, last;
    int count;
    register int i __asm__("$19");

    /* Start the scan from the same zero used for the success count. */
    count = 0;
    __asm__ ("" : "+r"(count));
    i = count;
    do {
        if (!(((mask >> i) ^ 1) & 1)) {
            float angle, speed;
            register float fall __asm__("$f20");
            u8 *chunk;

            mobyAnimGetBlendShapeRange_Metropolis(moby, &first, &last);
            angle = randomAngleRadians_Metropolis();
            speed = randomFloatRange_Metropolis(low, high) * (1.0f / 60.0f);
            velocity[0] = vaFastCosf_Metropolis(angle) * speed;
            velocity[1] = vaFastSinf_Metropolis(angle) * speed;
            velocity[2] = 0.0f;
            velocity[2] = randomFloatRange_Metropolis(minZ, maxZ) * (1.0f / 60.0f);
            if (D_00242B3C)
                vecTransformByMatrix3_Metropolis(velocity, velocity, moby + 192);
            storeLoadedSumXYZ(velocity, velocity, offset);

            if (spin == -1.0f)
                spin = randomFloatRange_Metropolis(90.0f, 270.0f);
            if (gravity == -1.0f)
                fall = randomFloatRange_Metropolis(10.0f, 20.0f);
            else
                fall = randomFloatRange_Metropolis(gravity * 0.7f, gravity * 1.3f);
            gravity = fall;
            timer = timer > 180 ? randomIntRangeInclusive_Metropolis(180, timer) : timer;

            chunk = spawnImpactChunk(moby, 2, *(short *)(moby + 170), i, (UyaQuadword *)moby + 1,
                (UyaQuadword *)moby + 15, velocity, spin, sound, timer, extra, 128, fall);
            /* Preserve the slot even when the allocation failed. */
            chunks[i] = chunk;
            if (chunk)
                count++;
        }
    } while (++i < 15);

    if (emit) {
        Emitter *callback = mobyCallOClassHelper18Default_Metropolis(0x1cd7, 4);
        if (callback)
            (*callback)(count, chunks, effect, 7, 5, scale, -100000.0f);
    }
    if (link)
        effectMultiTargetLinkCreateOClass1be6_Metropolis(count, chunks, link, flags, 30, strength);
}
