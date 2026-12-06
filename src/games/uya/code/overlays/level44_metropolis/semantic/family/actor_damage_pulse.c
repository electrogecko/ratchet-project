/* Family-two actor damage classification and pulse state (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef unsigned char *(*MobyGetObjectCallback)(unsigned char *moby);
typedef int (*GuberRelationCallback)(unsigned char *object, unsigned char *targetMoby);

extern void mobyUpdateColorPulse_Metropolis(void *moby, void *context);            /* 0x47a680 */
extern void mobyColorPulseResetMaskState_Metropolis(void *moby, void *context);    /* 0x47fe58 */
extern int mobyColorPulseMaskAllowsCurrentBit_Metropolis(void *moby, void *ctx);   /* 0x47ff28 */
extern unsigned char *vaMobyGetDamageFunc_Metropolis(void *moby, int mask, int x); /* 0x477090 */
extern int vaFastDecTimeShort_Metropolis(void *timer);                            /* 0x451ba8 */
extern float mobyEffectQueryStateValue_Metropolis(void *moby, void *damage);       /* 0x4770e8 */
extern void mobyUpdateTimedThresholdBits_Metropolis(
    void *moby, void *thresholds, void *health);                                  /* 0x482c90 */
extern unsigned char *vaGetMobyFunctions_Metropolis(void *moby);                  /* 0x485d80 */
extern void vecScale_Metropolis(float *dst, const float *src, float scale);        /* 0x451f48 */
extern int metropolisRecoveredDirectCall_00480568(
    void *moby, void *context, const float *impulse, int code, int extra);         /* 0x480568 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                         /* 0x475180 */
extern void family2ObjectNoopMaintenance_Metropolis(void);                        /* 0x531168 */

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;                                /* 0x2485dc */
extern unsigned char *g_family2DamageMeterMobys_Metropolis[2];                    /* 0x248780 */
extern int g_family2PlayerDamageMeters_Metropolis[];                              /* 0x290678 */
extern int g_frameCounter;                                                        /* 0x2412ac */
extern int g_mobyDamageFrameStamp;                                                /* gp -0x6e94 */

#define MOBY_POSITION              0x10
#define MOBY_STATE                 0x20
#define MOBY_MODE_BITS             0x34
#define MOBY_PVARS                 0x68
#define MOBY_GUBER                 0x90
#define MOBY_OWNER_BYTE            0x95
#define MOBY_COLL_DAMAGE           0xA8
#define MOBY_OCLASS                0xAA
#define MOBY_PARENT                0xB8
#define MOBY_FACING                0xC0

#define HEALTH_REMAINING           0x00
#define HEALTH_MAX                 0x04
#define HEALTH_TIMER               0x06
#define HEALTH_STATE_SHORT         0x1C
#define HEALTH_METER               0x17

#define DAMAGE_IMPULSE             0x10
#define DAMAGE_ATTACKER            0x20
#define DAMAGE_SCALE               0x2C
#define DAMAGE_FLAGS               0x30

#define CTX_STATE                  0x10
#define CTX_HIT_COUNT              0x1A
#define CTX_SUPPRESS               0x38
#define CTX_HEIGHT                 0x40
#define CTX_LAST_TICK              0x44
#define CTX_OWNER                  0x48
#define CTX_MIN_FRACTION           0x58
#define CTX_HEAVY_FRACTION         0x5C
#define CTX_ATTACKER_INDEX         0x70
#define CTX_NO_FRIENDLY_HIT        0x75
#define CTX_NO_FLOOR               0x77
#define CTX_SAME_CLASS_SCALE       0xA8
#define CTX_MODE_SCALE             0xAC

#define HIT_MINOR                 1
#define HIT_MEDIUM                2
#define HIT_HEAVY                 3
#define HIT_FATAL                 4
#define HIT_FORCED                6

/* family2ActorUpdateDamagePulseState  1364 bytes / 341 instructions
 * contract : (moby,context,stateMode) -> classified hit code, or zero when rejected/no damage
 * confidence: high -- guards, descriptor filter, scaling, health/meter updates, classification, impulse, applier, and state tail are proven
 * matchable : no -- retail uses trapping `neg` for elapsed-time absolute value at 0x531828
 * risks    : the unnamed applier at 0x480568 owns final acceptance semantics; field names describe use
 *
 * ## THE DAMAGE DESCRIPTOR CAN BE REMOVED WITHOUT CANCELLING DAMAGE
 *
 * Expiring the health timer or a root-object relationship callback clears the descriptor, but the
 * queried damage path still runs. Pulse-mask acceptance or target Z below context +0x40 replaces
 * queried damage with current health and also drops descriptor identity. Health is then always
 * reduced by the resulting amount and optional timed thresholds are updated.
 *
 * Damage is credited only when the target equals one of two tracked mobys, into separate 0x270-byte
 * meter banks as trunc(damage*32). Classification is fatal, heavy, medium, or minor by health and
 * context fractions; attacker oClass 71 can promote the sub-minimum case. Nonzero stateMode collapses
 * codes 1..3 to six. Successful application stamps the context and performs its state transition;
 * rejection by the applier still returns the classified code after the maintenance hook.
 */
int family2ActorUpdateDamagePulseState_Metropolis(
    unsigned char *moby, unsigned char *context, int stateMode)
{
    unsigned char *pvars;
    unsigned char *health;
    unsigned char *thresholds;
    unsigned char *damage;
    unsigned char *targetGuber;
    float descriptorScale = 0.0f;
    float damageAmount;
    float minDamage;
    float impulse[4];
    int code = 0;
    int i;

    if ((*(unsigned short *)(moby + MOBY_MODE_BITS) & 0x20) == 0)
        return 0;
    targetGuber = *(unsigned char **)(moby + MOBY_GUBER);
    pvars = *(unsigned char **)(moby + MOBY_PVARS);
    thresholds = *(unsigned char **)(pvars + 0x20);
    if (context == 0)
        return 0;
    health = *(unsigned char **)(pvars + 0x00);
    if (health == 0)
        return 0;

    mobyUpdateColorPulse_Metropolis(moby, context);
    mobyColorPulseResetMaskState_Metropolis(moby, context);
    damage = vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);
    if (vaFastDecTimeShort_Metropolis(health + HEALTH_TIMER) == 0)
        damage = 0;

    if (damage != 0) {
        unsigned char *attacker = *(unsigned char **)(damage + DAMAGE_ATTACKER);
        if (attacker != 0 && targetGuber != 0) {
            unsigned char *root = attacker;
            unsigned char *functions;
            unsigned char *object;
            while (*(unsigned char **)(root + MOBY_PARENT) != 0)
                root = *(unsigned char **)(root + MOBY_PARENT);
            functions = vaGetMobyFunctions_Metropolis(root);
            object = (*(MobyGetObjectCallback *)(functions + 0x04))(root);
            if (object != 0 &&
                (*(GuberRelationCallback *)(
                    *(unsigned char **)(object + 0x14) + 0x1C))(
                        object, *(unsigned char **)(targetGuber + 0x18))) {
                damage = 0;
                moby[MOBY_COLL_DAMAGE] = 0xFF;
            }
        }
    }

    if (damage != 0) {
        unsigned char *attacker = *(unsigned char **)(damage + DAMAGE_ATTACKER);
        descriptorScale = *(float *)(damage + DAMAGE_SCALE);
        if (*(float *)(context + CTX_SAME_CLASS_SCALE) != 0.0f &&
            attacker != 0 &&
            *(short *)(moby + MOBY_OCLASS) == *(short *)(attacker + MOBY_OCLASS)) {
            *(float *)(damage + DAMAGE_SCALE) = descriptorScale *
                *(float *)(context + CTX_SAME_CLASS_SCALE);
        }
        if (stateMode != 0) {
            *(float *)(damage + DAMAGE_SCALE) *=
                *(float *)(context + CTX_MODE_SCALE);
        }
    }

    if (*(short *)(health + HEALTH_STATE_SHORT) == 8)
        *(short *)(health + HEALTH_STATE_SHORT) = 10;

    damageAmount = mobyEffectQueryStateValue_Metropolis(moby, damage);
    moby[MOBY_COLL_DAMAGE] = 0xFF;
    if (mobyColorPulseMaskAllowsCurrentBit_Metropolis(moby, context) ||
        *(float *)(moby + MOBY_POSITION + 8) < *(float *)(context + CTX_HEIGHT)) {
        damageAmount = *(float *)(health + HEALTH_REMAINING);
        damage = 0;
    }
    *(float *)(health + HEALTH_REMAINING) -= damageAmount;
    if (thresholds != 0)
        mobyUpdateTimedThresholdBits_Metropolis(moby, thresholds, health);
    if (damageAmount == 0.0f)
        return 0;

    for (i = 0; i < 2; ++i) {
        if (g_family2DamageMeterMobys_Metropolis[i] == moby) {
            int *meter = g_family2PlayerDamageMeters_Metropolis +
                i * (0x270 / 4) + health[HEALTH_METER];
            *meter += (int)(damageAmount * 32.0f);
        }
    }

    *(short *)(context + CTX_ATTACKER_INDEX) = -1;
    if (damage != 0 && *(unsigned char **)(damage + DAMAGE_ATTACKER) != 0) {
        *(short *)(context + CTX_ATTACKER_INDEX) = (short)(
            (*(unsigned char **)(damage + DAMAGE_ATTACKER) -
             vaBEGIN_MOBY_PTR_Metropolis) >> 8);
    }

    minDamage = (float)*(short *)(health + HEALTH_MAX) *
                *(float *)(context + CTX_MIN_FRACTION);
    if (context[CTX_NO_FLOOR] == 0) {
        int elapsed = g_frameCounter - *(int *)(context + CTX_LAST_TICK);
        int gap = minDamage <= 0.0f ? 90 : 300;
        if (elapsed <= 0)
            elapsed = -elapsed; /* Retail uses trapping `neg`. */
        if (elapsed > gap && damageAmount < minDamage)
            damageAmount = minDamage;
    }

    if (*(float *)(health + HEALTH_REMAINING) <= 0.0f) {
        code = HIT_FATAL;
    } else {
        float maximum = (float)*(short *)(health + HEALTH_MAX);
        if (maximum * *(float *)(context + CTX_HEAVY_FRACTION) <= damageAmount) {
            code = HIT_HEAVY;
        } else if (maximum * *(float *)(context + CTX_MIN_FRACTION) <= damageAmount) {
            code = HIT_MEDIUM;
        } else {
            unsigned char *attacker =
                damage != 0 ? *(unsigned char **)(damage + DAMAGE_ATTACKER) : 0;
            if (damageAmount != 0.0f && context[CTX_NO_FLOOR] == 0 &&
                attacker != 0 && *(short *)(attacker + MOBY_OCLASS) == 71) {
                code = HIT_MEDIUM;
            } else if (descriptorScale != 0.0f) {
                code = HIT_MINOR;
            }
        }
    }
    if (stateMode != 0 && (unsigned int)(code - 1) <= 2)
        code = HIT_FORCED;
    if (code == 0 || (*(unsigned short *)(context + CTX_SUPPRESS) & 3) != 0)
        return 0;

    if (moby[MOBY_OWNER_BYTE] == context[CTX_OWNER] && code < HIT_FATAL) {
        if (context[CTX_NO_FRIENDLY_HIT] != 0 || context[CTX_HIT_COUNT] < 2)
            return 0;
    }

    if (damage != 0 && (*(int *)(damage + DAMAGE_FLAGS) & 1) != 0) {
        impulse[0] = *(float *)(damage + DAMAGE_IMPULSE + 0x00);
        impulse[1] = *(float *)(damage + DAMAGE_IMPULSE + 0x04);
        impulse[2] = *(float *)(damage + DAMAGE_IMPULSE + 0x08);
        impulse[3] = *(float *)(damage + DAMAGE_IMPULSE + 0x0C);
    } else {
        vecScale_Metropolis(impulse, (float *)(moby + MOBY_FACING), -1.0f);
        impulse[2] = 1.0f;
        *(unsigned int *)&impulse[3] = 0x45AFDF66;
    }

    if (metropolisRecoveredDirectCall_00480568(
            moby, context, impulse, code, -1) != 0) {
        *(int *)(context + CTX_LAST_TICK) = g_mobyDamageFrameStamp;
        if (context[CTX_OWNER] != 0xFF && context[CTX_OWNER] != 0) {
            mobySetStateAndRememberPrevious_Metropolis(
                moby, context[CTX_STATE], context[CTX_OWNER]);
        } else if (context[CTX_STATE] != 0xFF && context[CTX_STATE] != 0) {
            mobySetStateAndRememberPrevious_Metropolis(
                moby, context[CTX_STATE], -1);
        }
        context[CTX_HIT_COUNT] = 0;
    }

    family2ObjectNoopMaintenance_Metropolis();
    return code;
}
