/* Compact sound attenuation, backend-config, and ambient reset helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_soundHandleRecords_Metropolis[];      /* 0x1fe1a0 */
extern float D_249FC0[4];
extern unsigned char D_2B5560[];
extern float vecDistance_Metropolis(const float *lhs, const float *rhs);
extern int soundEvaluateAttenuationCurve_Metropolis(
    float distance, float nearDistance, float farDistance,
    const void *definition, int forceQuadratic);

/* soundEvaluateEmitterAttenuation_Metropolis  24 instructions
 * contract : measure source-to-listener distance and evaluate the definition's curve
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : null listener selects the fixed global listener origin
 *
 * ## EVALUATES ONE EMITTER AGAINST AN EXPLICIT OR DEFAULT LISTENER
 */
int soundEvaluateEmitterAttenuation_Metropolis(
    const unsigned char *handleState, const float *sourcePosition,
    const float *listenerOrigin, int forceQuadratic)
{
    const unsigned char *definition;
    float distance;

    if (listenerOrigin == 0)
        listenerOrigin = D_249FC0;
    distance = vecDistance_Metropolis(sourcePosition, listenerOrigin);
    definition = *(const unsigned char *const *)(handleState + 4);
    return soundEvaluateAttenuationCurve_Metropolis(
        distance, *(const float *)(definition + 0),
        *(const float *)(definition + 4), definition, forceQuadratic);
}

/* soundSetBackendMixConfig_Metropolis  29 instructions
 * contract : publish five mix settings and set dirty bits 1/4/2 by changed group
 * confidence: high -- the fifth integer lane is proven as the paired delay byte
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : masterSetting is always written but never marks the dirty byte
 *
 * ## UPDATES BACKEND MIX GROUPS AND ACCUMULATES THEIR DIRTY MASK
 */
void soundSetBackendMixConfig_Metropolis(
    int masterSetting, int effectMode, int effectDepth,
    int effectDelay, int effectDelayExtra)
{
    unsigned char *state = g_soundHandleRecords_Metropolis;

    *(int *)(state + 0xB0) = masterSetting;
    if (state[0x40] != (unsigned char)effectMode) {
        state[0x40] = (unsigned char)effectMode;
        state[0x43] |= 1u;
    }
    if (*(int *)(state + 0xB4) != effectDepth) {
        *(int *)(state + 0xB4) = effectDepth;
        state[0x43] |= 4u;
    }
    if (state[0x41] != (unsigned char)effectDelay ||
        state[0x42] != (unsigned char)effectDelayExtra) {
        state[0x41] = (unsigned char)effectDelay;
        state[0x42] = (unsigned char)effectDelayExtra;
        state[0x43] |= 2u;
    }
}

/* soundClearAmbientEmitterRecords_Metropolis  25 instructions
 * contract : initialize selected fields in twelve 0x60-byte ambient records
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bytes/words outside the listed fields are intentionally untouched
 *
 * ## RESETS TWELVE AMBIENT EMITTER SLOTS TO THEIR RETAIL SENTINELS
 */
void soundClearAmbientEmitterRecords_Metropolis(void)
{
    int index;

    for (index = 0; index < 12; ++index) {
        unsigned char *record = D_2B5560 + index * 0x60;
        record[0] = 0;
        record[1] = 0xFFu;
        record[2] = 0xFFu;
        record[3] = 0xFFu;
        *(unsigned short *)(record + 4) = 0xFFFFu;
        *(unsigned int *)(record + 8) = 0;
        *(unsigned int *)(record + 0x0C) = 0;
        *(unsigned int *)(record + 0x10) = 0xFFFFFFFFu;
        *(unsigned int *)(record + 0x14) = 0;
        *(unsigned int *)(record + 0x18) = 0xFFFFFFFFu;
    }
}
