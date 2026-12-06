/* 1a1b damage, release, pulse and reaction-animation processing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyUpdateColorPulse_Metropolis(void *moby, void *pulse);           /* 0x47a680 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);           /* 0x531470 */
extern void *vaMobyGetDamageFunc_Metropolis(void *moby, int mask, int mode);    /* 0x477090 */
extern int vaFastDecTimeShort_Metropolis(short *timer);                         /* 0x451ba8 */
extern void *vaGetMobyFunctions_Metropolis(void *moby);                        /* 0x485d80 */
extern void mobyStartColorPulse_Metropolis(void *moby, void *pulse);            /* 0x47a5b8 */
extern float mobyEffectQueryStateValue_Metropolis(void *moby, void *damage);   /* 0x4770e8 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                /* 0x530cf0 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int ticks); /* 0x474e40 */
extern void mobyUpdateTimedThresholdBits_Metropolis(void *moby, void *table, float *value); /* 0x482c90 */

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc -- pointer */

#define MOBY_STATE          0x0020
#define MOBY_ANIM_FIELD_42  0x0042
#define MOBY_ANIM_SEQUENCE  0x0043
#define MOBY_MOTION_FLAGS   0x0060
#define MOBY_PVAR           0x0068
#define MOBY_GUBER          0x0090
#define MOBY_COLL_DAMAGE    0x00A8
#define MOBY_OCLASS         0x00AA
#define MOBY_PARENT         0x00B8

#define GUBER_TARGET_MOBY       0x0018
#define PV_TIMER_STATE_PTR      0x0000
#define PV_THRESHOLD_TABLE      0x0020
#define PV_HEALTH_OR_TIMER      0x0030
#define PV_COLOR_PULSE          0x0130
#define PV_EMPTY_RELEASE_TIMER  0x02E4

#define DAMAGE_SOURCE_MOBY      0x0020
#define DAMAGE_SCALAR           0x002C

#define CONFIG_TERMINAL_STATE   0x0010
#define CONFIG_LAST_DAMAGER     0x0070
#define CONFIG_DAMAGE_SCALE     0x00A8

/* effect1a1bApplyDamageAndMotion  944 bytes / 236 instructions
 * contract : (void *moby, void *stateConfig, int actorUid, int unused, int damageMode) -> int
 * confidence: high
 * matchable: unlikely -- hidden mode, function-map/object virtual calls, and dead return tail
 * risks    : state-config fields and timer-state subfields remain structural
 *
 * Damage mode arrives in hidden `$8`, selecting mask one versus `0x10000`. After querying damage,
 * retail decrements `timerState+6` and discards the record when that helper returns zero. A live
 * source is walked to its root, passed through the root's function-map `getObject`, then rejected
 * when the resulting object's virtual method accepts `guber+0x18`.
 *
 * Damage pulses byte `pvars+0x137` to 0x80, can scale same-oClass damage, and subtracts the queried
 * amount from the timer/health pointer. Empty health queues release only when the local latch is set
 * and current state differs from the config terminal state. The final 90/300-frame calculation is
 * dead exactly as in 109f damage; `$2` is unconditionally zeroed.
 */
int effect1a1bApplyDamageAndMotion_Metropolis(
    void *mobyPtr, void *stateConfigPtr, int actorUid, int unused, int damageMode)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *config = (unsigned char *)stateConfigPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    float *timerState = *(float **)(p + PV_TIMER_STATE_PTR);
    void *thresholds = *(void **)(p + PV_THRESHOLD_TABLE);
    int mask = damageMode == 0 ? 0x10000 : 1;
    void *damage;
    float amount;
    (void)unused;

    mobyUpdateColorPulse_Metropolis(moby, config);
    if (*(float *)(p + PV_HEALTH_OR_TIMER) <= 0.0f) {
        ++*(int *)(p + PV_EMPTY_RELEASE_TIMER);
    }
    if (*(int *)(p + PV_EMPTY_RELEASE_TIMER) > 200) {
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
    }

    damage = vaMobyGetDamageFunc_Metropolis(moby, mask, 0);
    if (vaFastDecTimeShort_Metropolis((short *)((unsigned char *)timerState + 6)) == 0) {
        damage = 0;
    }
    if (damage != 0) {
        unsigned char *source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
        if (source != 0 && guber != 0) {
            unsigned char *root = source;
            void **functions;
            void *object;
            while (*(unsigned char **)(root + MOBY_PARENT) != 0) {
                root = *(unsigned char **)(root + MOBY_PARENT);
            }
            functions = (void **)vaGetMobyFunctions_Metropolis(root);
            object = ((void *(*)(void *))functions[1])(root);
            if (object != 0) {
                void **vtable = *(void ***)((unsigned char *)object + 0x14);
                int (*reject)(void *, void *) = (int (*)(void *, void *))vtable[7];
                if (reject(object, *(void **)(guber + GUBER_TARGET_MOBY)) != 0) {
                    damage = 0;
                    moby[MOBY_COLL_DAMAGE] = 0xFF;
                }
            }
        }
        if (damage != 0) {
            unsigned char *source;
            p[PV_COLOR_PULSE + 7] = 0x80;
            mobyStartColorPulse_Metropolis(moby, p + PV_COLOR_PULSE);
            source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
            if (*(float *)(config + CONFIG_DAMAGE_SCALE) != 0.0f && source != 0 &&
                *(short *)(moby + MOBY_OCLASS) == *(short *)(source + MOBY_OCLASS)) {
                *(float *)((unsigned char *)damage + DAMAGE_SCALAR) *=
                    *(float *)(config + CONFIG_DAMAGE_SCALE);
            }
        }
    }

    amount = mobyEffectQueryStateValue_Metropolis(moby, damage);
    moby[MOBY_COLL_DAMAGE] = 0xFF;
    *timerState -= amount;
    if (*(float *)(p + PV_HEALTH_OR_TIMER) <= 0.0f &&
        family2MobyGetLocalStateLatch_Metropolis(moby) &&
        moby[MOBY_STATE] != config[CONFIG_TERMINAL_STATE]) {
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
    } else if (damage != 0 && *(float *)(p + PV_HEALTH_OR_TIMER) * 0.01f < amount &&
               moby[MOBY_ANIM_SEQUENCE] != 4) {
        mobyAnimBlendToSequence_Metropolis(moby, 4, 0, 10);
    }
    if (thresholds != 0) {
        mobyUpdateTimedThresholdBits_Metropolis(moby, thresholds, timerState);
    }

    if (amount == 0.0f) {
        if ((moby[MOBY_ANIM_FIELD_42] == 4 || moby[MOBY_ANIM_SEQUENCE] == 4) &&
            (moby[MOBY_MOTION_FLAGS] & 2) != 0) {
            int sequence = moby[MOBY_STATE] == 4 ? 3 : 2;
            if (moby[MOBY_ANIM_SEQUENCE] != sequence) {
                mobyAnimBlendToSequence_Metropolis(moby, sequence, 0, 10);
            }
        }
    } else {
        unsigned char *source = 0;
        *(short *)(config + CONFIG_LAST_DAMAGER) = -1;
        if (damage != 0) {
            source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
        }
        if (source != 0) {
            *(short *)(config + CONFIG_LAST_DAMAGER) =
                (short)((source - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
        }
    }
    /* Retail computes an age predicate here, then overwrites `$2` with zero. */
    return 0;
}
