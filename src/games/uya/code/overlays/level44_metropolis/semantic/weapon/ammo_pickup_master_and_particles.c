/* Ammo-pickup master arbitration and visible particle emission.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int D_1A5F78;
extern unsigned int D_2412AC;
extern float D_246AD4;
extern float D_246AD8;
extern float D_246ADC;
extern int D_246AE0;
extern int D_246AE4;
extern void *D_2594A0[8];

extern float vecDistanceSquared_Metropolis(
    const float *first, const float *second);
extern int ammoPickupCanBeCollectedByPlayer_Metropolis(
    void *player, Moby *pickup);
extern void ammoPickupQueuePickupEvent_Metropolis(
    void *pickup, int playerHandle);
extern int ammoPickupHasQueuedResetEvent_Metropolis(void *pickup);
extern void *ammoPickupQueueResetEvent_Metropolis(void *pickup);
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);
extern unsigned int vaColorLerpFunc_Metropolis(
    float blend, unsigned int firstColor, unsigned int secondColor);
extern void *vaPartType3bSpawnFollowedLifetime_Metropolis(
    float scale, const float *position, unsigned int color,
    unsigned char phase, int textureIndex, int alternateSprite,
    short lifetime, int followMode, Moby *followMoby);

#define AP_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))

/* ammoPickupMasterCallback_Metropolis  80 instructions
 * contract : arbitrate collection/reset events while master; invalidate two
 *            replicated pVar words when master ownership is lost
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player-slot pointers, pickup pVars, and each player handle word
 *            are trusted exactly as retail trusts them
 *
 * ## MODE ZERO IS THE MASTER PATH; EVERY OTHER VALUE INVALIDATES TWO WORDS
 * Active states 1 and 2 scan all eight player slots. The first live player
 * inside the squared-distance threshold who passes the collection predicate
 * contributes its word at +0x00 as the queued event payload, then the scan
 * returns immediately. State zero and states above three do nothing.
 *
 * State three queues reset only when pVar +0x14 and +0x18 are both positive,
 * pVar +0x14 is earlier than `globalTick - pVar[+0x18]`, and no reset event is
 * already pending. Nonzero master mode instead writes -1 to pVar +0x00/+0x04.
 */
void ammoPickupMasterCallback_Metropolis(Moby *moby, int masterMode)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (masterMode != 0) {
        AP_I32(pvars, 0x00) = -1;
        AP_I32(pvars, 0x04) = -1;
        return;
    }

    if ((unsigned char)moby->state < 3) {
        int i;

        if (moby->state == 0) {
            return;
        }

        for (i = 0; i < 8; ++i) {
            unsigned char *player = (unsigned char *)D_2594A0[i];

            if (player != 0 &&
                vecDistanceSquared_Metropolis(
                    (const float *)(player + 0xA0), moby->position) <
                    D_246AD4 &&
                ammoPickupCanBeCollectedByPlayer_Metropolis(player, moby)) {
                ammoPickupQueuePickupEvent_Metropolis(
                    moby, *(int *)player);
                return;
            }
        }
        return;
    }

    if (moby->state == 3 &&
        AP_I32(pvars, 0x14) > 0 &&
        AP_I32(pvars, 0x18) > 0 &&
        AP_I32(pvars, 0x14) < D_1A5F78 - AP_I32(pvars, 0x18) &&
        !ammoPickupHasQueuedResetEvent_Metropolis(moby)) {
        ammoPickupQueueResetEvent_Metropolis(moby);
    }
}

/* ammoPickupEmitDrawParticles_Metropolis  85 instructions
 * contract : emit four phase-shifted type-3b particles around a drawn pickup
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the particle spawner's effective a0-a3/t0-t3/f12 ABI is wider
 *            than Ghidra's no-argument prototype and cannot be expressed by
 *            the recovered retail C calling convention
 *
 * ## THE SOURCE VECTOR IS THE MOBY'S BOUNDING SPHERE, NOT ITS POSITION
 * `vecScale(2^-10, sp, moby)` consumes the first quad at +0x00. That is the
 * bounding-sphere quad in the shared Moby layout; the call does not add +0x10.
 *
 * ## FOUR PARTICLES SHARE A TRIANGLE-WAVE COLOR BLEND
 * Each phase is `(clock + i*20) & 255`; retail folds its inverted normalized
 * value about 0.5 with `abs`. The pVar colors at +0x28/+0x2c are passed in that
 * order. Particle scale is `(D_246AD8 + i*D_246ADC) * moby.scale / classScale`.
 *
 * ## PHASE BYTE SELECTION IS A TWO-BIT FOUR-WAY PERMUTATION
 * For i=0..3 the byte is respectively `clock`, `255-clock`, `2*clock`, and
 * `255-2*clock`, truncated to eight bits. The remaining restored spawner inputs
 * are texture index D_246AE4, alternate-sprite flag D_246AE0, lifetime 2, and
 * zero follow mode/owner.
 */
void ammoPickupEmitDrawParticles_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    float scaledPosition[4];
    int phaseOffset = 0;
    int i = 0;

    vecScale_Metropolis(0.0009765625f, scaledPosition, moby->bSphere);

    do {
        unsigned int phase = (D_2412AC + phaseOffset) & 0xFF;
        unsigned int phaseByte = (unsigned char)D_2412AC;
        float blend;
        float particleScale;
        unsigned int color;

        phaseOffset += 20;
        blend = 0.5f - (float)(int)(255 - phase) / 255.0f;
        if (blend < 0.0f) {
            blend = -blend;
        }
        color = vaColorLerpFunc_Metropolis(
            blend, AP_I32(pvars, 0x28), AP_I32(pvars, 0x2C));

        particleScale = (D_246AD8 + (float)i * D_246ADC) *
            (moby->scale / *(float *)((unsigned char *)moby->pClass + 0x24));

        if ((i & 2) != 0) {
            phaseByte *= 2;
        }
        if ((i & 1) != 0) {
            phaseByte = 255 - phaseByte;
        }

        vaPartType3bSpawnFollowedLifetime_Metropolis(
            particleScale, scaledPosition, color, (unsigned char)phaseByte,
            D_246AE4, D_246AE0, 2, 0, 0);
        ++i;
    } while (i < 4);
}
