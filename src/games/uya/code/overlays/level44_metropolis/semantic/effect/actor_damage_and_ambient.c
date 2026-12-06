/* Shared actor ambient-particle emission and damage/timed-state processing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float randomFloatRange_Metropolis(float lo, float hi);                 /* 0x474788 */
extern int randomIntMod_Metropolis(int modulus);                              /* 0x474710 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint,
                                                  float *out);                 /* 0x46bb60 */
extern void vaPartType4aSpawnScaleFromSource_Metropolis(void *moby,
                                                         const float *position,
                                                         const float *velocity,
                                                         const void *source,
                                                         int count);           /* 0x494058 */
extern void mobyUpdateColorPulse_Metropolis(void *moby, void *pulse);         /* 0x47a680 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);         /* 0x531470 */
extern void *vaMobyGetDamageFunc_Metropolis(void *moby, int mask, int mode);  /* 0x477090 */
extern int vaFastDecTimeShort_Metropolis(void *timer);                        /* 0x451ba8 */
extern void *vaGetMobyFunctions_Metropolis(void *moby);                       /* 0x485d80 */
extern void mobyStartColorPulse_Metropolis(void *moby, void *pulse);          /* 0x47a5b8 */
extern float mobyEffectQueryStateValue_Metropolis(void *moby, void *damage);  /* 0x4770e8 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);              /* 0x530cf0 */
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state,
                                                        int previous);         /* 0x475180 */
extern void mobyUpdateTimedThresholdBits_Metropolis(void *moby,
                                                     const void *thresholds,
                                                     void *timerState);        /* 0x482c90 */

extern int g_effectAmbientJoint;                    /* 0x246f28 */
extern unsigned char g_effectAmbientSources[3][16]; /* 0x246f30 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;  /* 0x2485dc */
extern int g_effectPhaseClock;                      /* 0x2412ac */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_STATE        0x0020
#define MOBY_DRAWN        0x0031
#define MOBY_PVAR         0x0068
#define MOBY_COLL_DAMAGE  0x00A8
#define MOBY_OCLASS       0x00AA
#define MOBY_PARENT       0x00B8

#define PV_TIMER_STATE       0x0000
#define PV_THRESHOLD_TABLE   0x0020
#define PV_STATE_VALUE       0x0030
#define PV_COLOR_PULSE       0x0160
#define PV_PULSE_MARKER      0x0167
#define PV_DEAD_FRAME_COUNT  0x02BC
#define PV_OWNER_SELECTOR    0x02C0

#define TIMER_VALUE          0x0000
#define TIMER_WEIGHT         0x0004  /* signed short */
#define TIMER_DAMAGE_GATE    0x0006  /* short countdown */

#define PULSE_TARGET_STATE   0x0010
#define PULSE_FRAME_STAMP    0x0044
#define PULSE_PREVIOUS_STATE 0x0048
#define PULSE_TIMER_SCALE    0x0058
#define PULSE_SOURCE_INDEX   0x0070  /* short */
#define PULSE_SUPPRESS_AGE   0x0077  /* byte */
#define PULSE_DAMAGE_SCALE   0x00A8

#define DAMAGE_MOBY          0x0020
#define DAMAGE_MAGNITUDE     0x002C

/* effectActorEmitAmbientParticles  168 bytes / 42 instructions
 * contract : (Moby *moby, void *unusedPvars) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- hand-written assembly (MMI `por`)
 * risks    : the 16-byte source records are opaque; their selection and complete spawn call are
 *            read directly from assembly
 *
 * ## THE FUNCTION IS HAND-WRITTEN SOLELY TO ZERO A QUADWORD WITH `por`
 *
 * The drawn gate's delay slot is `por $2,$0,$0`, and the resulting 128-bit zero is saved with
 * `sq`. GCC emits neither MMI instruction for ordinary C initialization, so the function is
 * semantically reconstructable but not C-matchable.
 *
 * ## GHIDRA INVENTED FLOAT/INTEGER PARAMETERS AND HID THE REAL FIVE-ARGUMENT SPAWN
 *
 * The only live incoming value is moby in `$4`; the caller also passes pvars in `$5`, which is
 * overwritten by the global joint load before use. The downward velocity is
 * `(0,0,-random(1,2)/60,0)`. Joint position and velocity are separate stack quads.
 *
 * `randomIntMod(3) << 4` selects one of three 16-byte records at `0x246f30`, then the particle
 * spawn receives `(moby, jointPosition, velocity, selectedSource, 1)` in `$4..$8`. Ghidra emits
 * the call with no arguments at all.
 */
void effectActorEmitAmbientParticles_Metropolis(void *mobyPtr, void *unusedPvars)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    Vec4 jointPosition;
    Vec4 velocity = {0.0f, 0.0f, 0.0f, 0.0f}; /* retail uses `por` + `sq` */
    int sourceIndex;

    (void)unusedPvars;
    if (moby[MOBY_DRAWN] == 0) {
        return;
    }

    velocity.z = -(randomFloatRange_Metropolis(1.0f, 2.0f) * (1.0f / 60.0f));
    mobyGetJointWorldPosition_Metropolis(moby, g_effectAmbientJoint,
                                         (float *)&jointPosition);
    sourceIndex = randomIntMod_Metropolis(3);
    vaPartType4aSpawnScaleFromSource_Metropolis(
        moby, (float *)&jointPosition, (float *)&velocity,
        g_effectAmbientSources[sourceIndex], 1);
}

/* effectActorApplyDamageAndTimedState  860 bytes / 215 instructions
 * contract : (Moby *moby, ColorPulse *pulse, int actorUid, int unusedA3,
 *             int narrowDamageMask) -> int (always 0)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two virtual methods are identified only by table offsets; threshold/pulse field
 *            names describe use rather than authoritative engine types
 *
 * ## THE FIFTH INTEGER ARGUMENT SELECTS BETWEEN MASK 1 AND MASK 0x10000
 *
 * Ghidra stops at `$7` and shows four parameters. `$8` is saved at entry: zero selects damage
 * mask `0x10000`, nonzero selects mask `1`. `$7` is genuinely unused. The only visible caller
 * passes both as zero, but the branch and alternate mask are real.
 *
 * ## DAMAGE IS DISCARDED THROUGH THREE INDEPENDENT GATES
 *
 *  1. `vaFastDecTimeShort(timerState+6)` returning zero clears the damage result.
 *  2. A hit oClass `0x1849` whose pvar `+0x2c` equals this actor's pvar `+0x2c0` is ignored.
 *  3. The hit moby's topmost parent is converted through its function table to an object; that
 *     object's virtual `+0x1c(object, ownerSelector)` may reject the hit. This arm also writes
 *     moby `collDamage = 0xff`.
 *
 * The parent climb has an empty body and follows `+0xb8` until the root. Do not replace it with
 * the original hit moby when reconstructing the virtual dispatch.
 *
 * ## A NONZERO STATE VALUE DRIVES WORK EVEN WHEN THE DAMAGE POINTER WAS CLEARED
 *
 * `mobyEffectQueryStateValue(moby, damage)` is called after all gates and may receive null. Its
 * float return is always subtracted from `*timerState`, and `collDamage` is set to `0xff`
 * unconditionally afterward. Pulse source index `+0x70` is reset to `-1` whenever that float is
 * nonzero, then replaced by the hit-moby array index only when an accepted damage record and hit
 * moby both exist.
 *
 * Damage magnitude at `damage+0x2c` is loaded in the delay slot of the pulse-scale zero test, so
 * the load occurs and is discarded when the multiplier is zero (and also when the hit moby is
 * null). The source keeps an explicit early temporary for that byte-relevant redundant load.
 *
 * ## THE FINAL AGE COMPARISON IS COMPUTED AND DISCARDED
 *
 * For nonzero state value, the tail chooses 90 ticks when
 * `timerState.short[+4] * pulse[+0x58] <= 0`, otherwise 300. If pulse byte `+0x77` is zero it
 * computes `abs(g_effectPhaseClock - pulse[+0x44])`, compares `limit < age`, and then executes
 * `daddu $2,$0,$0`, overwriting the boolean before return. Preserve the dead comparison; this
 * function always returns zero.
 *
 * When pvar `+0x30 <= 0`, a frame counter at `+0x2bc` increments. After 200 frames, every state
 * except `0x1c` queues release. The counter is not reset here if the value becomes positive.
 */
int effectActorApplyDamageAndTimedState_Metropolis(void *mobyPtr, void *colorPulsePtr,
                                                    int actorUid, int unusedA3,
                                                    int narrowDamageMask)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pulse = (unsigned char *)colorPulsePtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *timerState = *(unsigned char **)(pvars + PV_TIMER_STATE);
    void *thresholdTable = *(void **)(pvars + PV_THRESHOLD_TABLE);
    unsigned char *damage;
    unsigned char *hitMoby;
    unsigned char *rootMoby;
    unsigned char *functions;
    unsigned char *object;
    void *vtable;
    void *(*getObject)(void *);
    int (*acceptsSelector)(void *, int);
    float stateValue;
    int deadFrames;
    int limit;
    int age;
    int expired;
    float damageMagnitude;

    (void)unusedA3;
    mobyUpdateColorPulse_Metropolis(moby, pulse);

    deadFrames = *(int *)(pvars + PV_DEAD_FRAME_COUNT);
    if (*(float *)(pvars + PV_STATE_VALUE) <= 0.0f) {
        deadFrames++;
        *(int *)(pvars + PV_DEAD_FRAME_COUNT) = deadFrames;
    }
    if (deadFrames > 200 && moby[MOBY_STATE] != 0x1C) {
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
    }

    damage = (unsigned char *)vaMobyGetDamageFunc_Metropolis(
        moby, narrowDamageMask ? 1 : 0x10000, 0);
    if (vaFastDecTimeShort_Metropolis(timerState + TIMER_DAMAGE_GATE) == 0) {
        damage = 0;
    }

    if (damage != 0) {
        hitMoby = *(unsigned char **)(damage + DAMAGE_MOBY);
        if (hitMoby != 0
            && *(short *)(hitMoby + MOBY_OCLASS) == 0x1849
            && *(void **)(hitMoby + MOBY_PVAR) != 0
            && *(int *)(*(unsigned char **)(hitMoby + MOBY_PVAR) + 0x2C)
                   == *(int *)(pvars + PV_OWNER_SELECTOR)) {
            damage = 0;
        }
    }

    if (damage != 0) {
        hitMoby = *(unsigned char **)(damage + DAMAGE_MOBY);
        if (hitMoby != 0) {
            rootMoby = hitMoby;
            while (*(void **)(rootMoby + MOBY_PARENT) != 0) {
                rootMoby = *(unsigned char **)(rootMoby + MOBY_PARENT);
            }

            functions = (unsigned char *)vaGetMobyFunctions_Metropolis(rootMoby);
            getObject = *(void *(**)(void *))(functions + 4);
            object = (unsigned char *)getObject(rootMoby);
            if (object != 0) {
                vtable = *(void **)(object + 0x14);
                acceptsSelector = *(int (**)(void *, int))((unsigned char *)vtable + 0x1C);
                if (acceptsSelector(object, *(int *)(pvars + PV_OWNER_SELECTOR)) != 0) {
                    damage = 0;
                    moby[MOBY_COLL_DAMAGE] = 0xFF;
                }
            }
        }
    }

    if (damage != 0) {
        pvars[PV_PULSE_MARKER] = 200;
        mobyStartColorPulse_Metropolis(moby, pvars + PV_COLOR_PULSE);

        damageMagnitude = *(float *)(damage + DAMAGE_MAGNITUDE); /* bc1t delay-slot load */
        hitMoby = *(unsigned char **)(damage + DAMAGE_MOBY);
        if (*(float *)(pulse + PULSE_DAMAGE_SCALE) != 0.0f
            && hitMoby != 0
            && *(short *)(moby + MOBY_OCLASS) == *(short *)(hitMoby + MOBY_OCLASS)) {
            *(float *)(damage + DAMAGE_MAGNITUDE) =
                damageMagnitude * *(float *)(pulse + PULSE_DAMAGE_SCALE);
        }
    }

    stateValue = mobyEffectQueryStateValue_Metropolis(moby, damage);
    moby[MOBY_COLL_DAMAGE] = 0xFF;
    *(float *)(timerState + TIMER_VALUE) -= stateValue;

    if (*(float *)(pvars + PV_STATE_VALUE) <= 0.0f
        && family2MobyGetLocalStateLatch_Metropolis(moby)
        && moby[MOBY_STATE] != pulse[PULSE_TARGET_STATE]) {
        mobySetStateAndRememberPrevious_Metropolis(
            moby, pulse[PULSE_TARGET_STATE], pulse[PULSE_PREVIOUS_STATE]);
    } else if (damage != 0
               && *(float *)(pvars + PV_STATE_VALUE) * 0.01f < stateValue
               && moby[MOBY_STATE] != 0x16) {
        mobySetStateAndRememberPrevious_Metropolis(moby, 0x16, -1);
    }

    if (thresholdTable != 0) {
        mobyUpdateTimedThresholdBits_Metropolis(moby, thresholdTable, timerState);
    }

    if (stateValue != 0.0f) {
        *(short *)(pulse + PULSE_SOURCE_INDEX) = -1;
        if (damage != 0) {
            hitMoby = *(unsigned char **)(damage + DAMAGE_MOBY);
            if (hitMoby != 0) {
                *(short *)(pulse + PULSE_SOURCE_INDEX) =
                    (short)(((int)(hitMoby - vaBEGIN_MOBY_PTR_Metropolis)) >> 8);
            }
        }

        limit = (float)*(short *)(timerState + TIMER_WEIGHT)
                    * *(float *)(pulse + PULSE_TIMER_SCALE) <= 0.0f
                ? 90 : 300;
        if (pulse[PULSE_SUPPRESS_AGE] == 0) {
            age = g_effectPhaseClock - *(int *)(pulse + PULSE_FRAME_STAMP);
            if (age <= 0) {
                age = -age;
            }
            expired = limit < age;
            (void)expired; /* retail `slt`, immediately overwritten by `move $2,$0` */
        }
    }
    return 0;
}
