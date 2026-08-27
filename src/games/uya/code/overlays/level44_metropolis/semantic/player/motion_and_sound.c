/* Player sine motion, collision probe, sound slot teardown and position snap
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastSinf_Metropolis(float x);
extern float vaFastCosf_Metropolis(float x);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern void dampFloatTowardTarget_Metropolis(float *value, float target, float rate);
extern void playerSoundTickPatternGroup_Metropolis(void *out, void *owner);
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);
extern void vaPlayerSetPosRotFunc_Metropolis(unsigned char *p, int a, int b,
                                             int state, int c, int d, int e,
                                             int f, int g);
extern void drInitVars_Metropolis(void *dr, const float *position, int time);
extern void playerBuildYawOffsetMovementPoint_Metropolis(unsigned char *p,
                                                         float *out, int mode,
                                                         float yaw, float pitch,
                                                         float distance);
extern int vaCollLineFix_Metropolis(const float *from, const float *to, int flags,
                                    void *a, void *b);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern void soundStopHandle_Metropolis(int handle);
extern int vaFastDecTimeShort_Metropolis(void *timer);
extern void playerUpdateTurnTowardIdealThrust_Metropolis(unsigned char *p);

extern unsigned char g_netSession[];        /* 0x1a5e50 */
#define SESSION_TIME_BASE 0x128

extern unsigned char g_playerSoundOwners[];   /* 0x2258f0, stride 1472 */
extern unsigned char g_playerSoundGroupFlags[]; /* 0x1a5a3e, one byte per player */
extern int g_playerSoundAccum[];              /* %gp_rel -0x5c58, one word each */
extern unsigned char g_loopingSoundSlots[];   /* 0x1fe1a0, 0x80 per slot */
extern float g_collisionProbeHit[];           /* 0x25ba20 */

/* Player offsets, on top of the earlier files:
 *   +0x00a0  q  position
 *   +0x00f0  m  the moby-relative basis source
 *   +0x01f4  f  probe origin height offset
 *   +0x03d0  q  surf-bob state, saved from +0xfc0
 *   +0x03e8  f  saved from +0xfd0
 *   +0x03e7  b  surf-bob phase selector
 *   +0x03f8  h  \  two counters ticked together, each gating the other
 *   +0x03fa  h  /
 *   +0x0614  f  anim rate                +0x061c  w  anim rate mode
 *   +0x0624  f  anim rate divisor
 *   +0x0628  f  animation clock
 *   +0x00f0  m  euler source
 *   +0x19e4  b  primary state marker (obfuscated)
 *   +0x2400  w  looping sound slot ids, nine channels
 *   +0x2424  w  the sound each channel requested
 *   +0x2524  w  the player's Moby
 *   +0x2558  w  remote packet source
 */
#define P_POSITION       0x00A0
#define P_PROBE_HEIGHT   0x01F4
#define P_SURF_SAVE_Q    0x03D0
#define P_SURF_SAVE_F    0x03E8
#define P_SURF_PHASE     0x03E7
#define P_SURF_TIMER_A   0x03F8
#define P_SURF_TIMER_B   0x03FA
#define P_ANIM_RATE      0x0610
#define P_ANIM_DIV       0x0614
#define P_ANIM_MODE      0x061C
#define P_ANIM_CLOCK     0x0628
#define P_THRUST         0x0FB4
#define P_THRUST_VEC     0x0FC0
#define P_THRUST_F       0x0FD0
#define P_MARKER_A       0x19E4
#define P_SOUND_SLOTS    0x2400
#define P_SOUND_IDS      0x2424
#define P_MOBY           0x2524
#define P_REMOTE_SOURCE  0x2558

#define SOUND_CHANNELS   9
#define SOUND_SLOT_BYTES 0x80
#define PLAYER_SOUND_STRIDE 1472

/* playerSoundUpdateAllPatternOutputs  51 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two globals at 0x2258f0 and 0x1a5a3e are named from this use alone
 *
 * Ticks all eight players' sound pattern groups and folds each result into a
 * per-player accumulator.
 *
 * ## The accumulator wraps at 255 by subtraction, not by masking
 *
 * `accum += delta`, and if the sum reaches 256 the **wrapped** value `sum - 255` is
 * stored and a flag byte at `+0x188` is set to 1. So the wrap point is 255 and the
 * modulus is 255, not 256 -- a sum of exactly 256 stores 1, not 0. Reproduced; a
 * `& 0xff` would agree for every input except the boundary and differ by one there.
 *
 * ## The flag pair is cleared on both of the two skip paths
 *
 * A player whose `+0x558` is clear, or whose group byte is clear, has `+0x188` and
 * `+0x189` zeroed. So absence is published rather than left stale, which is why the
 * two early exits are not a single branch.
 *
 * `+0x189` takes the tick's second output byte, unrelated to the accumulator.
 */
void playerSoundUpdateAllPatternOutputs_Metropolis(void)
{
    unsigned char out[8];
    unsigned char *owner = g_playerSoundOwners;
    int i;

    for (i = 0; i < 8; i++) {
        if (owner[0x558] == 0) {
            owner[0x188] = 0;
            owner[0x189] = 0;
        } else {
            playerSoundTickPatternGroup_Metropolis(out, owner);
            if (g_playerSoundGroupFlags[i] == 0) {
                owner[0x188] = 0;
                owner[0x189] = 0;
            } else {
                int sum = g_playerSoundAccum[i] + *(int *)&out[0];

                if (sum >= 256) {
                    g_playerSoundAccum[i] = sum - 255;
                    owner[0x188] = 1;
                } else {
                    g_playerSoundAccum[i] = sum;
                    owner[0x188] = 0;
                }
                owner[0x189] = out[4];
            }
        }
        owner += PLAYER_SOUND_STRIDE;
    }
}

/* playerUpdateSineMotionVector2  49 instructions
 * contract : (unsigned char *out, float *phaseA, float *phaseB, float amplitude,
 *             float stepA, float stepB) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The two-axis form of `playerUpdateSineMotionScalar`. Writes a Lissajous pair into
 * `out->+0xf0` and `+0xf4`:
 *
 *     out[0] = amplitude * sin(phaseA) * sin(phaseB)
 *     out[1] = amplitude * sin(phaseA) * cos(phaseB)
 *
 * ## `sin(phaseA)` is computed twice, not reused
 *
 * Four trig calls where three would do -- `vaFastSinf(*phaseA)` runs once for each
 * output. The two results are identical and the compiler had no way to know it,
 * because `vaFastSinf` is an opaque call. Reproduced; folding it changes the call
 * count of a function whose cost is entirely in those calls.
 *
 * ## Both phases advance only after both outputs are written
 *
 * `angleAddWrapPi` runs twice at the end, so the outputs reflect the *incoming*
 * phases. A reconstruction advancing first would be one frame ahead and look correct
 * in motion.
 */
void playerUpdateSineMotionVector2_Metropolis(unsigned char *out, float *phaseA,
                                              float *phaseB, float amplitude,
                                              float stepA, float stepB)
{
    float a;

    a = vaFastSinf_Metropolis(*phaseA);
    *(float *)(out + 0xF0) = amplitude * a * vaFastSinf_Metropolis(*phaseB);

    a = vaFastSinf_Metropolis(*phaseA);
    *(float *)(out + 0xF4) = amplitude * a * vaFastCosf_Metropolis(*phaseB);

    *phaseA = angleAddWrapPi_Metropolis(*phaseA, stepA);
    *phaseB = angleAddWrapPi_Metropolis(*phaseB, stepB);
}

/* playerSetPosRotAndSnapHistory  58 instructions
 * contract : (unsigned char *p, int a, int b, int c) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Sets position and rotation from the player's decoded state, then re-seeds the
 * dead-reckoning record so history does not interpolate across the jump.
 *
 * ## The fourth decoder of the obfuscated-field family
 *
 * The eight-byte gather, `& 7` row walk, 255 stride and step of 5 are
 * `playerDecodeStateMarker` again -- here on `p + 0x19e4`, which state_marker.c
 * names `PLAYER_MARKER_A`. Parameters match the state-marker case exactly, unlike
 * the weapon-upgrade variant's 209/3.
 *
 * A zero marker byte skips the decode and passes **0** as the state, so an
 * uninitialised marker means state zero rather than "leave it alone".
 *
 * ## The snap is the second call, and it takes the current time
 *
 * `drInitVars(remote->+0x10, &p->+0xa0, sessionTime)` -- the dead-reckoning block
 * lives sixteen bytes into the remote source, and re-initialising it with the new
 * position and the current stamp is what discards the interpolation history. Doing
 * only the first call would teleport the player and then have the network smoothly
 * drag it back.
 */
void playerSetPosRotAndSnapHistory_Metropolis(unsigned char *p, int a, int b, int c)
{
    int state = 0;

    if (p[P_MARKER_A] != 0) {
        state = playerDecodeStateMarker_Metropolis(p + P_MARKER_A);
    }

    vaPlayerSetPosRotFunc_Metropolis(p, a, b, state, c, 0, 0, 0, 0);

    drInitVars_Metropolis(*(unsigned char **)(p + P_REMOTE_SOURCE) + 16,
                          (const float *)(p + P_POSITION),
                          *(int *)(g_netSession + SESSION_TIME_BASE));
}

/* playerScaleAnimRateTowardFrame  61 instructions
 * contract : (unsigned char *p, float targetTime, float scale, float rate,
 *             float damping) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Sets or damps the animation rate so the clock reaches a target time.
 *
 * ## A target behind the clock is a no-op
 *
 * `clock < targetTime` or return, before anything else. So this only ever speeds up
 * toward a future frame and never rewinds.
 *
 * ## The distance is measured differently depending on a mode word
 *
 * With `+0x61c` non-zero the remaining time is `targetTime - clock` directly. With it
 * zero the sequence's full length is computed instead --
 * `(1 / +0x614) * frameCount - clock` -- through the moby's current sequence record.
 * So mode zero targets the end of the sequence and ignores `targetTime` for the
 * distance while still using it as the gate.
 *
 * ## `damping == -1.0f` selects assignment over damping
 *
 * The computed rate goes straight into `+0x610` when the fifth argument is exactly
 * -1.0, and through `dampFloatTowardTarget` otherwise. An equality test on a float
 * as a mode selector -- fragile in general, safe here because -1.0 is exact and
 * callers pass a literal.
 *
 * A non-positive third argument returns before any of it.
 */
void playerScaleAnimRateTowardFrame_Metropolis(unsigned char *p, float targetTime,
                                               float scale, float rate,
                                               float damping)
{
    float clock = *(float *)(p + P_ANIM_CLOCK);
    float remaining;
    float divisor;
    float value;

    if (!(clock < targetTime)) {
        return;
    }

    if (*(int *)(p + P_ANIM_MODE) != 0) {
        remaining = targetTime - clock;
    } else {
        const unsigned char *moby = *(const unsigned char *const *)(p + P_MOBY);
        const unsigned char *cls = *(const unsigned char *const *)(moby + 0x24);
        const unsigned char *seqRec =
            *(const unsigned char *const *)(cls + moby[0x43] * 4 + 0x48);

        remaining = targetTime
                    + (1.0f / *(float *)(p + P_ANIM_DIV)) * (float)seqRec[0x10]
                    - clock;
    }

    if (!(0.0f < scale)) {
        return;
    }

    if (*(int *)(p + P_ANIM_MODE) != 0) {
        divisor = scale * *(float *)(p + P_ANIM_DIV);
    } else {
        const unsigned char *moby = *(const unsigned char *const *)(p + P_MOBY);

        divisor = scale * **(const float *const *)(moby + 0x5C);
    }

    value = (rate * remaining) / divisor;

    if (damping == -1.0f) {
        *(float *)(p + P_ANIM_RATE) = value;
        return;
    }
    dampFloatTowardTarget_Metropolis((float *)(p + P_ANIM_RATE), value, damping);
}

/* playerProbeForwardCollision  55 instructions
 * contract : (unsigned char *p, float *outDistance, float yawA, float yawB) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Builds two points at yaw offsets from the player and asks the collision system
 * whether the segment between them is clear.
 *
 * ## The two points use different yaws and the same pitch
 *
 * The first is built at `yawA` with distance `+0x1f4 - 0.02`; the second at `yawB`
 * with the *same* distance argument reused from `$f21`, which held `yawA`. So the
 * second point's distance is the first point's **yaw**. Reproduced exactly -- the
 * register is never reloaded and there is no path that sets it.
 *
 * That reads as a bug and may be one, but nothing here establishes it: the two
 * arguments are both small floats and no caller was read.
 *
 * ## The 0.02 is subtracted from the height, not the distance
 *
 * `0x3ca3d70a` is 0.02, taken off `+0x1f4` before the first call. The second call
 * gets `$f22` untouched. So the two probe points are not symmetric even in the
 * fields that are correct.
 *
 * ## The distance is only written when the caller asked for it
 *
 * A NULL `outDistance` still returns 1 on a hit; the `vecDistance` call against the
 * global hit point at 0x25ba20 is skipped. So the probe is usable as a pure
 * predicate at no cost.
 */
int playerProbeForwardCollision_Metropolis(unsigned char *p, float *outDistance,
                                           float yawA, float yawB)
{
    float pointA[4];
    float pointB[4];

    playerBuildYawOffsetMovementPoint_Metropolis(
        p, pointA, 1, *(float *)(p + P_PROBE_HEIGHT) - 0.02f, 0.0f, yawA);
    playerBuildYawOffsetMovementPoint_Metropolis(p, pointB, 1, yawB, 0.0f, yawA);

    if (vaCollLineFix_Metropolis(pointA, pointB, 2, 0, 0) == 0) {
        return 0;
    }
    if (outDistance != 0) {
        *outDistance = vecDistance_Metropolis(pointA, g_collisionProbeHit);
    }
    return 1;
}

/* playerResetSurfBobStateFromCurrentMovement  53 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Snapshots the current movement into the surf-bob save area, ticks two timers, and
 * scales the thrust by a fraction derived from whichever timer is running.
 *
 * ## Two timers that gate each other
 *
 * `+0x3f8` and `+0x3fa` are both ticked, and then each is only *written* when the
 * other is non-zero. So they alternate: setting one to 3 requires the other to be
 * live. Reading either in isolation makes the writes look unconditional.
 *
 * ## The fraction is an integer divide by 3, and the two arms differ
 *
 * Phase byte non-zero: `+0x3fa = 3`, then `phase / 3`.
 * Phase byte zero: `+0x3f8 = 3`, then `(3 - timerB) / 3`.
 *
 * Both are `div`, not reciprocal multiplies, and both feed `cvt.s.w`. So the thrust
 * ends up scaled by 0, 1/3, 2/3 or 1 -- a four-step quantisation, which is what makes
 * the integer divide the point rather than an artefact.
 *
 * ## The tail zeroes two words and re-runs the turn
 *
 * `+0xfd4` and `+0xfd8` are cleared **after** `playerUpdateTurnTowardIdealThrust`
 * runs, so the turn's own outputs into those fields are discarded. That ordering is
 * the whole reason this is a "reset".
 */
void playerResetSurfBobStateFromCurrentMovement_Metropolis(unsigned char *p)
{
    int phase;
    int fraction;

    *(float *)(p + P_SURF_SAVE_F) = *(float *)(p + 0x0FD0);
    *(long long *)(p + P_SURF_SAVE_Q) = *(long long *)(p + P_THRUST_VEC);
    *(long long *)(p + P_SURF_SAVE_Q + 8) = *(long long *)(p + P_THRUST_VEC + 8);

    vaFastDecTimeShort_Metropolis(p + P_SURF_TIMER_A);
    vaFastDecTimeShort_Metropolis(p + P_SURF_TIMER_B);

    phase = p[P_SURF_PHASE];
    if (phase != 0) {
        if (*(short *)(p + P_SURF_TIMER_A) != 0) {
            *(short *)(p + P_SURF_TIMER_B) = 3;
        }
        fraction = phase / 3;
    } else {
        if (*(short *)(p + P_SURF_TIMER_B) != 0) {
            *(short *)(p + P_SURF_TIMER_A) = 3;
        }
        fraction = (3 - *(short *)(p + P_SURF_TIMER_B)) / 3;
    }

    *(float *)(p + P_THRUST) = *(float *)(p + P_THRUST) * (float)fraction;

    playerUpdateTurnTowardIdealThrust_Metropolis(p);

    *(int *)(p + 0x0FD4) = 0;
    *(int *)(p + 0x0FD8) = 0;
}

/* playerStopLoopingMobySoundSlots  61 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Stops the looping sounds on all nine channels, but only those that still belong to
 * this player.
 *
 * ## Ownership is checked twice, against two different mobys
 *
 * The first test compares the slot's `+0xdc` against the channel's requested sound
 * id at `+0x2424`; the second compares it against the player's own moby at `+0x2524`.
 * Both must also see a zero at the slot's `+0xd0`. A slot failing either is left
 * running and its channel is **not** cleared -- so a sound reassigned to another
 * owner survives this teardown.
 *
 * ## The channel is cleared only on the path that stops the sound
 *
 * `-1` is written to `+0x2400 + channel * 4` inside the branch, not after it. Every
 * skip path leaves the stale slot id in place, which is what
 * `playerEnsureLoopingMobySoundSlot` then sees on the next start.
 *
 * ## Nine channels, counted 8 down to 0
 *
 * The sixth descending `bgez` loop in this project. Two cursors advance
 * independently: a pointer stepping 4 and a byte offset stepping 4, used to address
 * the same array two different ways in the same iteration.
 */
void playerStopLoopingMobySoundSlots_Metropolis(unsigned char *p)
{
    int channel;

    for (channel = 0; channel < SOUND_CHANNELS; channel++) {
        int requested = *(int *)(p + P_SOUND_IDS + channel * 4);
        int slotId = *(int *)(p + P_SOUND_SLOTS + channel * 4);
        const unsigned char *slot;

        if (requested == 0) {
            continue;
        }
        if (slotId == -1) {
            continue;
        }
        slot = g_loopingSoundSlots + slotId * SOUND_SLOT_BYTES;
        if (*(const int *)(slot + 0xDC) != requested || slot[0xD0] == 0) {
            continue;
        }
        if (requested == -1) {
            continue;
        }
        slot = g_loopingSoundSlots + requested * SOUND_SLOT_BYTES;
        if (*(const int *)(slot + 0xDC) != *(const int *)(p + P_MOBY)
            || slot[0xD0] == 0) {
            continue;
        }
        soundStopHandle_Metropolis(requested);
        *(int *)(p + P_SOUND_SLOTS + channel * 4) = -1;
    }
}
