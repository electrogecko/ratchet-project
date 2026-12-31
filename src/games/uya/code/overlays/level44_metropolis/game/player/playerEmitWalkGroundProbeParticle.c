/* shelf-compile-profile: g8_opt_stack_ps2eeas */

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


extern unsigned char g_mobyTransitionPoses[];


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
    speed = randomFloatRange_Metropolis(0.0f, 0.050000004f);

    dir[0] = vaFastCosf_Metropolis(angle) * speed
             + *(float *)(p + P_VELOCITY) * 0.75f;
    dir[1] = vaFastSinf_Metropolis(angle) * speed
             + *(float *)(p + P_VELOCITY + 4) * 0.75f;
    dir[2] = randomFloatRange_Metropolis(0.050000004f, 0.10833334f);

    lifetime = randomIntRangeInclusive_Metropolis(90, 120);

    if (*(float *)(p + P_GROUND_Z) - *(float *)(p + P_HEIGHT) < 0.25f) {
        vaPartType23SpawnGroundProbeFade_Metropolis(spawn, dir, 3, lifetime);
    } else {
        vaPartType23SpawnGroundProbeFade_Metropolis(spawn, dir, 1, lifetime);
    }

    *(int *)(p + P_PARTICLE_B) = randomIntMod_Metropolis(period);
}