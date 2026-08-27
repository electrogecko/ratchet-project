/* 109f paired-actor initialization and damage processing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int metropolisRecoveredDirectCall_0047cb88(void);                       /* 0x47cb88 */
extern void mobyAttitudeSetControllerTuning_Metropolis(
    float a, float b, float c, float d, void *moby);                            /* 0x485868 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);             /* 0x46a400 */
extern void mobySpawnInitFromSource_Metropolis(void *created, void *source);    /* 0x482fd8 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out); /* 0x46bb60 */
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int previous); /* 0x475180 */
extern void effect109fSyncPairAnimation_Metropolis(void *moby, int seq, int a, int b); /* 0x402028 */
extern void effect109fEmitReleaseParticleBurst_Metropolis(const float *position); /* 0x400318 */
extern void mobyUpdateColorPulse_Metropolis(void *moby, void *pulse);           /* 0x47a680 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);           /* 0x531470 */
extern void *vaMobyGetDamageFunc_Metropolis(void *moby, int mask, int mode);    /* 0x477090 */
extern void *vaGuberGetObjectByMoby_Metropolis(void *moby);                    /* 0x4e1460 */
extern void vaFastDecTimeShort_Metropolis(short *timer);                        /* 0x451ba8 */
extern void mobyStartColorPulse_Metropolis(void *moby, void *pulse);            /* 0x47a5b8 */
extern float mobyEffectQueryStateValue_Metropolis(void *moby, void *damage);   /* 0x4770e8 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                /* 0x530cf0 */
extern void mobyUpdateTimedThresholdBits_Metropolis(void *moby, void *table, float *value); /* 0x482c90 */

extern int *g_vaMissionDefCount;                      /* 0x2412a0 -- pointer */
extern int g_mobyAttitudeFrameNumber;                 /* 0x2412ac */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;   /* 0x2485dc -- pointer */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_CLASS          0x0024
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_FIELD_62       0x0062
#define MOBY_ROTATION_Z     0x00F8
#define MOBY_COLL_DAMAGE    0x00A8
#define MOBY_OCLASS         0x00AA
#define MOBY_PARENT         0x00B8
#define MOBY_COLL_DATA      0x0098

#define CLASS_COLLISION     0x0010
#define CLASS_MODE_BITS     0x0044

#define PV_HEALTH_PTR           0x0000
#define PV_THRESHOLD_TABLE      0x0020
#define PV_HEALTH_OR_TIMER      0x0030
#define PV_DAMAGE_COOLDOWN      0x0036
#define PV_COLOR_PULSE          0x0160
#define PV_PAIRED_109E          0x0270
#define PV_TARGET_FILTER        0x02A0
#define PV_EMPTY_RELEASE_TIMER  0x02CC
#define PV_ACTOR_TARGET_MODE    0x02F0

#define DAMAGE_SOURCE_MOBY      0x0020
#define DAMAGE_SCALAR           0x002C

/* effect109fInitRuntimeState  760 bytes / 190 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unlikely -- duplicated position stores and paired-moby restoration are hand-shaped
 * risks    : attitude fields remain structural
 *
 * Initializes the 109f attitude profile and ensures pvar `+0x270` is a live oClass-109e partner;
 * stale/null partners are replaced and initialized from the 109f. Retail does not test creation
 * failure before writing the new partner. Both actors restore class collision/mode, and the final
 * release-particle burst is emitted at the 109f position. The tuning helper consumes moby in `$4`
 * plus four independent float lanes, not the two inputs printed by Ghidra.
 */
void effect109fInitRuntimeState_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *paired;
    unsigned short mode;
    unsigned char *pclass;

    *(Vec4 *)(p + 0x240) = *(Vec4 *)(moby + MOBY_POSITION);
    *(float *)(p + 0x240) = *(float *)(moby + MOBY_POSITION);
    *(float *)(p + 0x244) = *(float *)(moby + MOBY_POSITION + 4);
    *(int *)(p + 0x2A4) = 0;
    *(float *)(p + 0x248) = *(float *)(moby + MOBY_POSITION + 8);
    *(int *)(p + 0x2A8) = metropolisRecoveredDirectCall_0047cb88();
    p[0x170] = 4;
    *(float *)(p + 0x19C) = 0.150000006f;
    p[0x1D7] = 1;
    p[0x167] = 0x80;
    *(short *)(p + 0x16C) = 4;
    *(short *)(p + 0x16E) = 15;
    p[0x1A8] = 1;
    *(float *)(p + 0x190) = 0.5f;
    *(float *)(p + 0x194) = 0.5f;
    *(int *)(p + 0x1DC) = -1;
    p[0x168] = 0;
    p[0x169] = 0;
    if (*(short *)(p + 0x34) == 0) {
        *(short *)(p + 0x34) = 20;
        *(float *)(p + 0x30) = 20.0f;
    }
    *(float *)(p + 0x40) = 2.0f;
    *(float *)(p + 0x288) = *(float *)(moby + MOBY_ROTATION_Z);
    *(float *)(p + 0x70) = 0.699999988f;
    *(float *)(p + 0x74) = 0.5f;
    *(float *)(p + 0x7C) = 1.0f;
    *(float *)(p + 0x80) = 1.89999998f;
    *(float *)(p + 0xA0) = 0.34906584f;
    *(float *)(p + 0x9C) = 0.00272222236f;
    *(int *)(p + 0xAC) = -1;
    *(float *)(p + 0xA4) = 0.0500000007f;
    *(float *)(p + 0x78) = 1.0f;
    mobyAttitudeSetControllerTuning_Metropolis(
        0.00166666671f, 0.100000009f, 0.00698131742f, 0.418879062f, moby);
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;

    paired = *(unsigned char **)(p + PV_PAIRED_109E);
    if (paired == 0 || *(short *)(paired + MOBY_OCLASS) != 0x109E ||
        paired[MOBY_STATE] == 0xFE || paired[MOBY_STATE] == 0xFF) {
        paired = (unsigned char *)vaMobyCreateFunc_Metropolis(0x109E, 0x80);
        *(unsigned char **)(p + PV_PAIRED_109E) = paired;
        mobySpawnInitFromSource_Metropolis(paired, moby);
    }
    mobyGetJointWorldPosition_Metropolis(moby, 0, (float *)(paired + MOBY_POSITION));
    if (*g_vaMissionDefCount >= 2) {
        moby[MOBY_FIELD_62] = 1;
        paired[MOBY_FIELD_62] = 1;
    }
    paired[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(paired + MOBY_DRAW_DIST) = 0x00FF;
    *(int *)(p + 0x298) = 0;
    *(int *)(p + 0x294) = 0x00010001;
    *(int *)(p + 0x340) = -1;
    mobySetStateAndRememberPrevious_Metropolis(moby, 1, 0);
    effect109fSyncPairAnimation_Metropolis(moby, 0, 0, 0);
    *(float *)(p + 0x278) = -10.0f;

    pclass = *(unsigned char **)(moby + MOBY_CLASS);
    mode = *(unsigned short *)(moby + MOBY_MODE_BITS) & 0xFFBE;
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    *(unsigned short *)(moby + MOBY_MODE_BITS) = (unsigned short)(mode |
        (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
    *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
    paired = *(unsigned char **)(p + PV_PAIRED_109E);
    if (paired != 0) {
        pclass = *(unsigned char **)(paired + MOBY_CLASS);
        mode = *(unsigned short *)(paired + MOBY_MODE_BITS) & 0xFFBE;
        *(unsigned short *)(paired + MOBY_MODE_BITS) = mode;
        *(unsigned short *)(paired + MOBY_MODE_BITS) = (unsigned short)(mode |
            (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
        *(void **)(paired + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
    }
    effect109fEmitReleaseParticleBurst_Metropolis((const float *)(moby + MOBY_POSITION));
}

/* effect109fApplyDamageAndMotion  880 bytes / 220 instructions
 * contract : (void *moby, void *config, int actorUid, int unused, int damageMode) -> int
 * confidence: high
 * matchable: unlikely -- parent-chain walk, virtual rejection call, and dead return tail
 * risks    : config byte/float meanings and damage-record fields remain structural
 *
 * Damage mode is a hidden `$8` input selecting query mask 1 versus `0x10000`. The 109f is queried
 * first, then its 109e partner. Sources matching oClass 1849 and the actor mode are ignored; other
 * sources are promoted to their root parent and can be rejected by a guber virtual method. Damage
 * cooldown blocks repeat hits, with oClass 108f extending it from 10 to 60 frames.
 *
 * The tail computes a 90/300-frame age limit from config fields, compares it with the global frame,
 * and then unconditionally writes zero to `$2`. It has no observable result; return is always zero.
 */
int effect109fApplyDamageAndMotion_Metropolis(
    void *mobyPtr, void *configPtr, int actorUid, int unused, int damageMode)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *config = (unsigned char *)configPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    float *health = *(float **)(p + PV_HEALTH_PTR);
    void *thresholds = *(void **)(p + PV_THRESHOLD_TABLE);
    void *damage;
    unsigned char *source;
    float amount;
    int mask = damageMode == 0 ? 0x10000 : 1;
    (void)unused;

    *(int *)(p + PV_TARGET_FILTER) = 0;
    mobyUpdateColorPulse_Metropolis(moby, config);
    if (*(float *)(p + PV_HEALTH_OR_TIMER) <= 0.0f) {
        ++*(int *)(p + PV_EMPTY_RELEASE_TIMER);
    }
    if (*(int *)(p + PV_EMPTY_RELEASE_TIMER) > 200) {
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
    }

    damage = vaMobyGetDamageFunc_Metropolis(moby, mask, 0);
    if (damage == 0) {
        unsigned char *paired = *(unsigned char **)(p + PV_PAIRED_109E);
        damage = vaMobyGetDamageFunc_Metropolis(paired, mask, 0);
        if (damage != 0) paired[MOBY_COLL_DAMAGE] = 0xFF;
    }
    if (damage != 0) {
        source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
        if (source != 0 && *(short *)(source + MOBY_OCLASS) == 0x1849 &&
            *(void **)(source + MOBY_PVAR) != 0 &&
            *(int *)(*(unsigned char **)(source + MOBY_PVAR) + 0x2C) ==
                *(int *)(p + PV_ACTOR_TARGET_MODE)) {
            damage = 0;
        }
    }
    if (damage != 0) {
        source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
        if (source != 0) {
            void *guber;
            while (*(unsigned char **)(source + MOBY_PARENT) != 0) {
                source = *(unsigned char **)(source + MOBY_PARENT);
            }
            guber = vaGuberGetObjectByMoby_Metropolis(source);
            if (guber != 0) {
                void **vtable = *(void ***)((unsigned char *)guber + 0x14);
                int (*reject)(void *, int) = (int (*)(void *, int))vtable[7];
                if (reject(guber, *(int *)(p + PV_ACTOR_TARGET_MODE)) != 0) {
                    damage = 0;
                    moby[MOBY_COLL_DAMAGE] = 0xFF;
                }
            }
            if (damage != 0) *(unsigned char **)(p + PV_TARGET_FILTER) = source;
        }
    }

    vaFastDecTimeShort_Metropolis((short *)(p + PV_DAMAGE_COOLDOWN));
    if (damage != 0 && *(short *)(p + PV_DAMAGE_COOLDOWN) != 0) {
        damage = 0;
        moby[MOBY_COLL_DAMAGE] = 0xFF;
    }
    if (damage != 0) {
        p[PV_COLOR_PULSE + 7] = 200;
        mobyStartColorPulse_Metropolis(moby, p + PV_COLOR_PULSE);
        source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
        if (*(float *)(config + 0xA8) != 0.0f && source != 0 &&
            *(short *)(moby + MOBY_OCLASS) == *(short *)(source + MOBY_OCLASS)) {
            *(float *)((unsigned char *)damage + DAMAGE_SCALAR) *= *(float *)(config + 0xA8);
        }
        *(short *)(p + PV_DAMAGE_COOLDOWN) = 10;
        if (source != 0 && *(short *)(source + MOBY_OCLASS) == 0x108F) {
            *(short *)(p + PV_DAMAGE_COOLDOWN) = 60;
        }
    }

    amount = mobyEffectQueryStateValue_Metropolis(moby, damage);
    moby[MOBY_COLL_DAMAGE] = 0xFF;
    *health -= amount;
    if (*(float *)(p + PV_HEALTH_OR_TIMER) <= 0.0f &&
        family2MobyGetLocalStateLatch_Metropolis(moby)) {
        mobySetStateAndRememberPrevious_Metropolis(moby, config[0x10], config[0x48]);
    }
    if (thresholds != 0) mobyUpdateTimedThresholdBits_Metropolis(moby, thresholds, health);
    if (amount != 0.0f) {
        *(short *)(config + 0x70) = -1;
        if (damage != 0) {
            source = *(unsigned char **)((unsigned char *)damage + DAMAGE_SOURCE_MOBY);
            if (source != 0) {
                *(short *)(config + 0x70) = (short)((source - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
            }
        }
    }
    /* Retail's remaining age-limit calculation is dead: `$2` is forced to zero afterward. */
    return 0;
}
