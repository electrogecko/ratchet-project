/* Lava-gun trail-ring insertion and compact particle emitters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int g_lavaGunTrailParticleBlendModes_Metropolis[2]; /* 0x246a30 */
extern int g_lavaGunTrailParticleCounterA_Metropolis;                /* 0x246a38 */
extern int g_lavaGunTrailParticleCounterB_Metropolis;                /* 0x246a3c */

extern int randomNext_Metropolis(void);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern void *vaPartType6dSpawnDampedDrift_Metropolis(
    const float *position, const float *velocity,
    int blend, float height);
extern void vaPartType19SpawnCollisionColorFade_Metropolis(
    float height, const float *position, const float *velocity,
    int sign, float rate);
extern int metropolisRecoveredDirectCall_004c3a10(
    float scaleX, float scaleY, float scaleZ,
    Moby *moby, const float *position);
extern void mode8ClearSlotState_Metropolis(int slotIndex);

void *lavaGunEmitTrailSegmentParticleA_Metropolis(
    Moby *moby, const float *segmentPosition);

/* lavaGunEmitCurrentTrailParticles_Metropolis  47 instructions
 * contract : derive the current active segment from the 35-entry trail ring,
 *            emit particle A on a 1/7 draw and type 0x19 on a 1/22 draw
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : ring counters and segment storage are trusted; randomNext may be
 *            negative, and retail uses signed remainder for both cadence tests
 *
 * ## THE TWO CADENCE DRAWS ARE INDEPENDENT
 *
 * Particle A performs its own random work before the second outer randomNext.
 * The type-0x19 call deliberately passes height -1, rate zero, and position plus
 * 0x10 as velocity.
 */
void lavaGunEmitCurrentTrailParticles_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int segmentIndex =
        (*(int *)(pvars + 0x38) + 2) - *(int *)(pvars + 0x34);
    unsigned char *segment;

    if (segmentIndex < 0)
        segmentIndex += 35;
    segment = *(unsigned char **)(pvars + 0x5C) + segmentIndex * 0x40;

    if (randomNext_Metropolis() % 7 == 0)
        lavaGunEmitTrailSegmentParticleA_Metropolis(
            moby, (const float *)segment);

    if (randomNext_Metropolis() % 22 == 0) {
        vaPartType19SpawnCollisionColorFade_Metropolis(
            -1.0f, (const float *)segment,
            (const float *)(segment + 0x10), 0, 0.0f);
    }
}

/* lavaGunAppendFlameTrailSegment_Metropolis  55 instructions
 * contract : replace the write-index segment, recycle its mode-8 slot, create
 *            a new unit-scale slot, initialize metadata, and advance the ring
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail lq/sq vector copies require EE MMI; pvar ring invariants,
 *            segment storage, and the mode-8 slot allocator are trusted
 *
 * ## WRAP SETS THE FULL LATCH; PRE-WRAP INSERTS GROW THE ACTIVE COUNT
 *
 * The old write index is always published to +0x38. A non-wrapping insert grows
 * +0x34 only while +0x30 is not one. On wrap, +0x30 becomes one and +0x24 is
 * reset to zero without incrementing +0x34.
 */
void lavaGunAppendFlameTrailSegment_Metropolis(
    Moby *moby, const float *position, const float *velocity, int kind)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int writeIndex = *(int *)(pvars + 0x24);
    unsigned char *segment =
        *(unsigned char **)(pvars + 0x5C) + writeIndex * 0x40;
    int oldSlot;
    int nextIndex;

    *(unsigned long long *)(segment + 0x00) =
        *(const unsigned long long *)(position + 0);
    *(unsigned long long *)(segment + 0x08) =
        *(const unsigned long long *)(position + 2);
    oldSlot = *(int *)(segment + 0x38);
    *(unsigned long long *)(segment + 0x10) =
        *(const unsigned long long *)(velocity + 0);
    *(unsigned long long *)(segment + 0x18) =
        *(const unsigned long long *)(velocity + 2);

    if (oldSlot >= 0)
        mode8ClearSlotState_Metropolis(oldSlot);
    *(int *)(segment + 0x38) =
        metropolisRecoveredDirectCall_004c3a10(
            1.0f, 1.0f, 1.0f, moby, (const float *)segment);
    *(int *)(segment + 0x30) = kind;
    *(int *)(segment + 0x34) = 0;
    *(int *)(segment + 0x3C) = 1;

    nextIndex = writeIndex + 1;
    *(int *)(pvars + 0x38) = writeIndex;
    *(int *)(pvars + 0x24) = nextIndex;
    if (nextIndex < 35) {
        if (*(int *)(pvars + 0x30) != 1)
            *(int *)(pvars + 0x34) = *(int *)(pvars + 0x34) + 1;
    } else {
        *(int *)(pvars + 0x30) = 1;
        *(int *)(pvars + 0x24) = 0;
    }
}

/* lavaGunEmitTrailSegmentParticleA_Metropolis  36 instructions
 * contract : emit a zero-velocity type-0x6d particle at a segment, choosing
 *            blend by the signed parity counter and height from pvar scale
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail zeroes a qword and uses unaligned ldl/ldr/sdl/sdr copies;
 *            a negative counter indexes before the two-entry blend table
 *
 * ## HEIGHT IS (PVAR +0x40 * 0.25) * 0.1
 *
 * The counter increment reloads the global after the spawner returns; it is not
 * derived from the pre-call value used to select the blend word.
 */
void *lavaGunEmitTrailSegmentParticleA_Metropolis(
    Moby *moby, const float *segmentPosition)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    float zeroVelocity[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned int blendWords[2];
    int phase = g_lavaGunTrailParticleCounterA_Metropolis;
    float height = (*(float *)(pvars + 0x40) * 0.25f) * 0.1f;
    void *part;

    *(unsigned long long *)&blendWords[0] =
        *(const unsigned long long *)&g_lavaGunTrailParticleBlendModes_Metropolis[0];
    part = vaPartType6dSpawnDampedDrift_Metropolis(
        segmentPosition, zeroVelocity,
        blendWords[phase % 2], height);
    g_lavaGunTrailParticleCounterA_Metropolis =
        g_lavaGunTrailParticleCounterA_Metropolis + 1;
    return part;
}

/* lavaGunEmitTrailSegmentParticleB_Metropolis  57 instructions
 * contract : normalize the supplied direction to 0.05, randomize height in
 *            [0.05, 0.1] times pvar scale times 0.1, and emit type 0x6d with
 *            blend selected by a second signed parity counter
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail qword-copies the direction and uses unaligned 64-bit table
 *            copies; a negative counter indexes before the blend table
 *
 * ## COUNTER B IS SAMPLED AFTER THE RANDOM FLOAT DRAW
 */
void lavaGunEmitTrailSegmentParticleB_Metropolis(
    Moby *moby, const float *segmentPosition, const float *direction)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    float velocity[4];
    unsigned int blendWords[2];
    float randomScale;
    int phase;

    *(unsigned long long *)&velocity[0] =
        *(const unsigned long long *)(direction + 0);
    *(unsigned long long *)&velocity[2] =
        *(const unsigned long long *)(direction + 2);
    vecNormalizeToLength_Metropolis(0.05f, velocity, velocity);

    *(unsigned long long *)&blendWords[0] =
        *(const unsigned long long *)&g_lavaGunTrailParticleBlendModes_Metropolis[0];
    randomScale = randomFloatRange_Metropolis(0.05f, 0.1f);
    phase = g_lavaGunTrailParticleCounterB_Metropolis;
    vaPartType6dSpawnDampedDrift_Metropolis(
        segmentPosition, velocity,
        blendWords[phase % 2],
        (randomScale * *(float *)(pvars + 0x40)) * 0.1f);
    g_lavaGunTrailParticleCounterB_Metropolis =
        g_lavaGunTrailParticleCounterB_Metropolis + 1;
}
