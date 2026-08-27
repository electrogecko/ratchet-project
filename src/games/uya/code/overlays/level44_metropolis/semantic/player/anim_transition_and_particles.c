/* Player animation transition and walk particle emitters (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int mobyAnimBlendRegistryAcquireSlot_Metropolis(void *moby);
extern void mobyAnimBuildTransitionScratchPose_Metropolis(void *moby, int selector);
extern void mobyAnimRefreshFramePointers_Metropolis(void *moby);
extern void mobyAnimPlaySequenceFrameSounds_Metropolis(void *moby, int sequence,
                                                       unsigned short frame);
extern void func_1264E0(int arg);
extern void playerClearPendingAnimFrameWindow_Metropolis(unsigned char *p);
extern void playerResolvePendingWeaponSwitch_Metropolis(unsigned char *p);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float angleSubWrapPi_Metropolis(float a, float b);
extern float vaFastCosf_Metropolis(float x);
extern float vaFastSinf_Metropolis(float x);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntMod_Metropolis(int m);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern void vaPartType2eSpawnRiseDampedFade_Metropolis(const float *a,
                                                       const float *b,
                                                       const float *c, float d,
                                                       float e);
extern void vaPartType23SpawnGroundProbeFade_Metropolis(const float *a,
                                                        const float *b, int kind,
                                                        int arg);

extern unsigned char g_mobyTransitionPoses[];   /* 0x26d7c0, 16 bytes per slot */

#define P_ANIM_RATE      0x0610
#define P_ANIM_DIV       0x0614
#define P_ANIM_MODE      0x061C
#define P_ANIM_FLAGS     0x0618
#define P_ANIM_TARGET    0x0620
#define P_ANIM_CLOCK     0x0628
#define P_SWITCH_ENABLE  0x1A05
#define P_PENDING_SEQ    0x2448
#define P_MOBY           0x2524
#define P_POSITION       0x00A0
#define P_HEIGHT         0x00A8
#define P_FACING         0x00B8
#define P_VELOCITY       0x0140
#define P_GROUND_Z       0x02C0
#define P_PARTICLE_A     0x0354
#define P_PARTICLE_B     0x0358

/* playerTransitionAnim  113 instructions
 * contract : (unsigned char *p, int sequence, int frame, int flags,
 *             float durationFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The player-side wrapper around the moby blend machinery, and it does two things
 * the moby version does not.
 *
 * ## The blend is only set up when a flag bit is present
 *
 * Bit 1 of `+0x618`. Without it the whole registry/scratch-pose sequence is skipped
 * and the moby's frame pair is written directly -- so a player transition is
 * sometimes a hard cut and sometimes a blend, decided by a field rather than by the
 * duration argument.
 *
 * ## The transition pose is copied twice, from two different sources
 *
 * `moby->+0x00` (a quadword) goes into the registry slot first; then, **if the
 * moby's `+0x42` is not 0xFF**, `moby->+0x80` overwrites it and `+0x42` is saved into
 * `+0xa9`. So a moby already mid-blend contributes its *current interpolated* pose
 * rather than its base one, which is what keeps a blend interrupted by another blend
 * from snapping.
 *
 * The selector passed to `mobyAnimBuildTransitionScratchPose` is `slot | 0x300` --
 * both mode bits set, where `mobyAnimBlendToSequenceEx` sets at most one. So the
 * player path always requests the combined scratch pose.
 *
 * ## A negative duration means "run backwards", and the frame index is derived
 *
 * `duration > 0` gives rate `1/duration` and target frame -1. Otherwise the rate is
 * 1.0 and the target is `trunc(-duration) - 1` -- so `-2.0` (the value
 * `playerResolvePendingWeaponSwitch` passes) means target frame 1. That is why the
 * sentinel is negative rather than zero: it carries a frame index in its magnitude.
 *
 * ## Frame sounds are suppressed by flag bit 3
 *
 * `frame - 1 < 11` unsigned and bit 3 clear. The window matches
 * `mobyAnimBlendToSequence`'s 1..11 rather than the `Ex` variant's 1..10 -- so the
 * player path follows the plain sibling.
 *
 * ## Flag bit 4 sets moby `+0x7e` bit 2 rather than clearing it
 *
 * Same inversion `mobyAnimBlendToSequenceEx` has at the same offset, so the two
 * agree on what that bit means.
 */
void playerTransitionAnim_Metropolis(unsigned char *p, int sequence, int frame,
                                     int flags, float durationFrames)
{
    unsigned char *moby = *(unsigned char **)(p + P_MOBY);
    int slot;

    if (*(int *)(p + P_ANIM_FLAGS) & 2) {
        *(int *)(moby + 0x44) = 0;
        slot = mobyAnimBlendRegistryAcquireSlot_Metropolis(moby);
        if (slot >= 0) {
            unsigned char *pose = g_mobyTransitionPoses + slot * 16;

            mobyAnimBuildTransitionScratchPose_Metropolis(moby, slot | 0x300);
            func_1264E0(0);

            *(long long *)(pose + 0) = *(long long *)(moby + 0x00);
            *(long long *)(pose + 8) = *(long long *)(moby + 0x08);

            if (moby[0x42] != 0xFF) {
                *(long long *)(pose + 0) = *(long long *)(moby + 0x80);
                *(long long *)(pose + 8) = *(long long *)(moby + 0x88);
                moby[0xA9] = moby[0x42];
            }
            moby[0x42] = 0xFF;
            moby[0x40] = (unsigned char)slot;
        }
    }

    moby[0x41] = (unsigned char)frame;
    moby[0x43] = (unsigned char)sequence;
    mobyAnimRefreshFramePointers_Metropolis(moby);

    if ((unsigned int)(frame - 1) < 11u && !(flags & 8)) {
        mobyAnimPlaySequenceFrameSounds_Metropolis(moby, sequence,
                                                  (unsigned short)frame);
    }

    if (0.0f < durationFrames) {
        *(float *)(p + P_ANIM_RATE) = 1.0f;
        *(float *)(p + P_ANIM_DIV) = 1.0f / durationFrames;
        *(int *)(moby + 0x44) = 0;
        *(int *)(p + P_ANIM_TARGET) = -1;
    } else {
        *(float *)(p + P_ANIM_DIV) = 1.0f;
        *(int *)(p + 0x0624) = 0;
        *(int *)(p + P_ANIM_TARGET) = (int)(-durationFrames) - 1;
        *(int *)(moby + 0x44) = 0;
    }

    playerClearPendingAnimFrameWindow_Metropolis(p);

    moby[0x6C] = (*(const unsigned char *const *)(
        *(const unsigned char *const *)(moby + 0x24) + sequence * 4 + 0x48))[0x11];

    if (flags & 0x10) {
        moby[0x7E] |= 0x04;
    } else {
        moby[0x7E] &= (unsigned char)~0x04;
    }

    *(int *)(p + P_ANIM_MODE) = 1;
    if (p[P_SWITCH_ENABLE] != 0) {
        return;
    }
    if (sequence == *(int *)(p + P_PENDING_SEQ)) {
        return;
    }
    playerResolvePendingWeaponSwitch_Metropolis(p);
}

/* playerEmitWalkRiseDampedParticlePair  114 instructions
 * contract : (unsigned char *p, int period, int threshold) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Spawns two rise-and-fade particles per firing, one on each side of the player's
 * facing, and reschedules itself.
 *
 * ## The counter is compared before it is used, and the comparison is inverted
 *
 * `+0x354` is incremented and stored, then `threshold < count` must hold. So the
 * threshold is a *floor* the counter must exceed, not a period it divides -- and the
 * counter keeps growing between firings rather than resetting each frame.
 *
 * ## The two particles differ by an angle sign, chosen by loop iteration
 *
 * Iteration 0 uses `angleAddWrapPi(facing, pi/2)` and iteration 1
 * `angleSubWrapPi(facing, pi/2)` -- 0x3f490fd8 is pi/2. So the pair is emitted
 * perpendicular to the facing, one either side, and the only difference between the
 * two passes is which wrap helper runs.
 *
 * ## The offset is 0.01 scaled to 18.0, then pulled back by 0.025
 *
 * `cos/sin(angle) * 0.00999` seeds a direction; `* 18.0` places the spawn point
 * relative to the player's position; then the direction itself has
 * `cos/sin(facing) * 0.025` **subtracted**. Two different angles feed the same two
 * fields -- the perpendicular one for placement and the facing one for the velocity
 * bias.
 *
 * ## The reschedule is a random draw, and a zero argument resets to zero
 *
 * With `period` non-zero the counter becomes `randomIntMod(period)`; with it zero the
 * counter is set to 0 and no draw happens. So the caller can force a hard reset by
 * passing zero, which is not obvious from a parameter named like a period.
 */
void playerEmitWalkRiseDampedParticlePair_Metropolis(unsigned char *p, int period,
                                                     int threshold)
{
    float dir[4];
    float spawn[4];
    int i;

    *(int *)(p + P_PARTICLE_A) += 1;
    if (!(threshold < *(int *)(p + P_PARTICLE_A))) {
        return;
    }

    for (i = 0; i < 2; i++) {
        float angle;
        float damping;

        if (i == 0) {
            angle = angleAddWrapPi_Metropolis(*(float *)(p + P_FACING),
                                              1.57079637f);
        } else {
            angle = angleSubWrapPi_Metropolis(*(float *)(p + P_FACING),
                                              1.57079637f);
        }

        dir[0] = vaFastCosf_Metropolis(angle) * 0.00999f;
        dir[1] = vaFastSinf_Metropolis(angle) * 0.00999f;
        dir[2] = 0.0f;

        spawn[0] = *(float *)(p + P_POSITION) + dir[0] * 18.0f;
        spawn[1] = *(float *)(p + P_POSITION + 4) + dir[1] * 18.0f;
        spawn[2] = *(float *)(p + P_GROUND_Z);

        dir[0] -= vaFastCosf_Metropolis(*(float *)(p + P_FACING)) * 0.025f;
        dir[1] -= vaFastSinf_Metropolis(*(float *)(p + P_FACING)) * 0.025f;

        damping = randomFloatRange_Metropolis(0.4f, 0.5f);
        vaPartType2eSpawnRiseDampedFade_Metropolis(
            spawn, dir, (const float *)(p + P_GROUND_Z),
            damping, (i == 0) ? 2.0f : -2.0f);
    }

    if (period == 0) {
        *(int *)(p + P_PARTICLE_A) = 0;
        return;
    }
    *(int *)(p + P_PARTICLE_A) = randomIntMod_Metropolis(period);
}

/* playerEmitWalkGroundProbeParticle  115 instructions
 * contract : (unsigned char *p, int period, int threshold) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The sibling emitter, on its own counter at `+0x358`, spawning a ground-probe
 * particle whose *kind* depends on how far the player is above the ground.
 *
 * ## Every position component gets its own random jitter
 *
 * Three independent `randomFloatRange(-0.15, 0.15)` draws, one per axis, plus a
 * fourth for the Z offset at 0.05 to 0.1. Four calls where a single vector jitter
 * would do -- and X and Y additionally take `velocity * 8.0`, so the spawn leads the
 * player's motion.
 *
 * ## The velocity contribution is scaled twice, differently
 *
 * 8.0 into the position and 0.75 into the particle's own direction, with the
 * direction also rotated by a fully random angle. So the particle is thrown roughly
 * downrange but sprayed.
 *
 * ## Height above ground picks between two particle kinds
 *
 * `groundZ - playerZ < 0.25` gives kind 3, otherwise kind 1. The subtraction is
 * ground minus player, so a player *below* the recorded ground gets a large positive
 * value and lands on kind 1 -- the branch is not symmetric about zero.
 *
 * ## The lifetime is drawn before the kind is known
 *
 * `randomIntRangeInclusive(90, 120)` runs first and its result is passed to whichever
 * spawn is chosen. Two call sites, one draw, so both kinds share the distribution.
 */
void playerEmitWalkGroundProbeParticle_Metropolis(unsigned char *p, int period,
                                                  int threshold)
{
    float spawn[4];
    float dir[4];
    float angle;
    float speed;
    int lifetime;

    *(int *)(p + P_PARTICLE_B) += 1;
    if (!(threshold < *(int *)(p + P_PARTICLE_B))) {
        return;
    }

    spawn[0] = *(float *)(p + P_POSITION)
               + randomFloatRange_Metropolis(-0.15f, 0.15f)
               + *(float *)(p + P_VELOCITY) * 8.0f;
    spawn[1] = *(float *)(p + P_POSITION + 4)
               + randomFloatRange_Metropolis(-0.15f, 0.15f)
               + *(float *)(p + P_VELOCITY + 4) * 8.0f;
    spawn[2] = *(float *)(p + P_GROUND_Z) + 0.1f;

    angle = randomAngleRadians_Metropolis();
    speed = randomFloatRange_Metropolis(0.0f, 0.05f);

    dir[0] = vaFastCosf_Metropolis(angle) * speed
             + *(float *)(p + P_VELOCITY) * 0.75f;
    dir[1] = vaFastSinf_Metropolis(angle) * speed
             + *(float *)(p + P_VELOCITY + 4) * 0.75f;
    dir[2] = randomFloatRange_Metropolis(0.05f, 0.108f);

    lifetime = randomIntRangeInclusive_Metropolis(90, 120);

    if (*(float *)(p + P_GROUND_Z) - *(float *)(p + P_HEIGHT) < 0.25f) {
        vaPartType23SpawnGroundProbeFade_Metropolis(spawn, dir, 3, lifetime);
    } else {
        vaPartType23SpawnGroundProbeFade_Metropolis(spawn, dir, 1, lifetime);
    }

    *(int *)(p + P_PARTICLE_B) = randomIntMod_Metropolis(period);
}
