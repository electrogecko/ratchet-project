/* Pickup hit feedback with its effect budget, and the impact-burst state machine
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaSoundMobyPlayFunc_Metropolis(int a, int b, void *moby);
extern int soundMarkHandleFlag40_Metropolis(int handle, const void *payload);
extern void vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(float a, float b,
                                                           const float *pos, int n,
                                                           unsigned int color);
extern void effectEmitImpactBurst_Metropolis(float a, float b, void *moby, int count,
                                             const void *ctx, int alpha);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);
extern void effectBudgetDecay_Metropolis(void *counter, int a, int amount); /* 0x477d88 */
extern int randomIntMod_Metropolis(int modulus);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern void vecCross_Metropolis(float *dst, const float *a, const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *euler);
extern void *effectOClass0307Create_Metropolis(const float *position, const float *rotation,
                                               unsigned char alphaStep, float initialScale,
                                               float perFrameScaleFactor);
extern void sharedEffectBurstCreate_Metropolis(float a, int variant, const float *pos,
                                               int b, int c, int d, int e);
extern int vaFastDecTimeInt_Metropolis(void *timer);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void weaponImpactBurstInitializePoints_Metropolis(void *moby);
extern void weaponImpactBurstEmitSmokePuff_Metropolis(void *moby, const float *point);
extern void weaponImpactBurstEmitCoreParticles_Metropolis(void *moby, const float *point);
extern void weaponImpactBurstEmitParticleArc_Metropolis(unsigned int kind, float scale,
                                                        void *moby, const float *point,
                                                        short seed, int n);

extern int g_effectPhaseClock;      /* 0x2412ac */
extern int g_hitSoundLastTick;      /* 0x2498f8 */
extern int g_hitSecondLastTick;     /* 0x2498fc */
extern int g_burstBudgetTick;       /* 0x247898 */
extern int g_burstBudgetUsed;       /* 0x24789c */
extern int g_mobySlotBudget;        /* 0x248500 -- remaining dynamic moby slots */

#define MOBY_POSITION  0x0010
#define MOBY_STATE     0x0020
#define MOBY_SUBSTATE  0x0021
#define MOBY_MODE_BITS 0x0034
#define MOBY_PVAR      0x0068
#define MOBY_COLL_DATA 0x0090
#define MOBY_OCLASS    0x00AA

/* weaponPickupPlayHitFeedback  246 instructions
 * contract : (unsigned char *moby, long long unused, unsigned char *damage) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the tiered budget ladder is a chain of short-circuit `&&`s whose register
 *            assignments interleave with the tests; the tier values are exact but the
 *            source's bracketing is inferred
 *
 * ## A RATE LIMITER WHOSE BODY IS ONLY ITS OWN TIMESTAMP
 *
 *     iVar2 = clock - g_hitSecondLastTick;
 *     if (iVar2 < 1) iVar2 = -iVar2;
 *     if (1 < iVar2) { g_hitSecondLastTick = clock; }
 *
 * Eight instructions to update a variable nothing else reads. The identical guard directly
 * above it *does* gate a sound. So this is a second limiter whose payload was removed and
 * whose bookkeeping was left behind -- dead, and it must be emitted.
 *
 * ## THE PARTICLE BUDGET IS A QUALITY LADDER KEYED ON REMAINING MOBY SLOTS
 *
 * `g_mobySlotBudget` (`0x248500`) is decremented once per successful `vaMobyCreateFunc`, so
 * the thresholds below are **slot counts, not kilobytes**. An earlier pass named this
 * `g_freeMemoryKb`; the mechanism is unchanged but the units were wrong.
 *
 * `g_mobySlotBudget` against 0xfb / 0xc9 / 0x97 / 100, crossed with `g_burstBudgetUsed`
 * against 4 / 9 / 14 / 20, yields a tier of 4, 3, 2, 1 or 0. Tier 0 skips the burst
 * entirely. So the effect degrades in four steps as either memory or the frame's burst count
 * runs down -- a real dynamic quality control, not a constant.
 *
 * ## The budget decays by elapsed/4 and resets past 240 ticks
 *
 * Under 241 ticks since the last hit, `effectBudgetDecay(&g_burstBudgetUsed, 0, elapsed >> 2)`;
 * past that, the counter is zeroed outright. The `!=` guard before the decay means a
 * same-tick second hit does not decay at all.
 *
 * ## Six particle spawns with two constants that differ in the fourth decimal
 *
 * One spawn at `1.075f` before the loop, then five at `1.0700f` (`0x3f89999a` vs
 * `0x3f88f5c3`). Two separate literals, not one value -- collapsing them changes the bytes.
 *
 * ## The oclass-to-count map has two shapes sharing one label
 *
 * `0x1f5` and `0x200` compute `min((1 << (tier-1)) - 1, 15)`; the pickup oclasses, `0x1af2`
 * and `0x1b4b` use a small lookup on the tier (1 -> 1, 2 -> 5, otherwise 0x25). Both arrive
 * at the same emit call.
 */
void weaponPickupPlayHitFeedback_Metropolis(unsigned char *moby, long long unused,
                                            unsigned char *damage)
{
    float point[4];
    float ctx[4];
    long long burstCtx[2];
    int elapsed;
    unsigned int tier;
    int count;
    short oClass;
    int i;

    elapsed = g_effectPhaseClock - g_hitSoundLastTick;
    if (elapsed < 1) {
        elapsed = -elapsed;
    }
    if (elapsed > 1) {
        int handle = vaSoundMobyPlayFunc_Metropolis(0, 0, moby);

        ctx[0] = 0.0f;
        ctx[1] = 0.0f;
        ctx[2] = 0.5f;
        ctx[3] = 0.0f;
        soundMarkHandleFlag40_Metropolis(handle, ctx);
        g_hitSoundLastTick = g_effectPhaseClock;
    }

    /* second limiter: updates its own timestamp and nothing else */
    elapsed = g_effectPhaseClock - g_hitSecondLastTick;
    if (elapsed < 1) {
        elapsed = -elapsed;
    }
    if (elapsed > 1) {
        g_hitSecondLastTick = g_effectPhaseClock;
    }

    point[0] = *(float *)(moby + MOBY_POSITION);
    point[1] = *(float *)(moby + MOBY_POSITION + 4);
    point[2] = *(float *)(moby + MOBY_POSITION + 8) + 0.3f;
    point[3] = *(float *)(moby + MOBY_POSITION + 12);

    vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(0.3f, 1.075f, point, 1, 0x40808080);
    for (i = 4; i > -1; i--) {
        vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(0.3f, 1.0700f, point, 1,
                                                       0x40808080);
    }

    if (damage == 0) {
        ctx[0] = 0.0f;
        ctx[1] = 0.0f;
        ctx[2] = 1.0f;
        ctx[3] = 0.0f;
    } else {
        ctx[0] = *(float *)(damage + 0x10);
        ctx[1] = *(float *)(damage + 0x14);
        ctx[2] = *(float *)(damage + 0x18);
        ctx[3] = *(float *)(damage + 0x1C);
    }

    elapsed = g_effectPhaseClock - g_burstBudgetTick;
    if (elapsed < 1) {
        elapsed = -elapsed;
    }
    if (elapsed < 0xF1) {
        if (g_effectPhaseClock != g_burstBudgetTick) {
            effectBudgetDecay_Metropolis(&g_burstBudgetUsed, 0, elapsed >> 2);
            g_burstBudgetTick = g_effectPhaseClock;
        }
    } else {
        g_burstBudgetTick = g_effectPhaseClock;
        g_burstBudgetUsed = 0;
    }

    if (g_mobySlotBudget >= 0xFB && g_burstBudgetUsed <= 4) {
        tier = 4;
    } else if (g_mobySlotBudget >= 0xC9 && g_burstBudgetUsed <= 9) {
        tier = 3;
    } else if (g_mobySlotBudget >= 0x97 && g_burstBudgetUsed <= 0xE) {
        tier = 2;
    } else if (g_mobySlotBudget <= 100) {
        tier = 0;
    } else {
        tier = (g_burstBudgetUsed < 0x14);
    }

    if (tier != 0) {
        count = 0;
        oClass = *(short *)(moby + MOBY_OCLASS);
        g_burstBudgetUsed += tier;

        if (oClass == 0x1F5 || oClass == 0x200) {
            count = (1 << ((tier - 1) & 0x1F)) - 1;
            if (count > 0xF) {
                count = 0xF;
            }
        } else if ((oClass >= 0x1ABA && oClass < 0x1AC2) || oClass == 0x1FF
                   || (oClass >= 0x1B09 && oClass < 0x1B0C) || oClass == 0x1AF2
                   || oClass == 0x1B4B) {
            if (tier == 2) {
                count = 5;
            } else if (tier < 3) {
                count = (tier == 1) ? 1 : 0x25;
            } else {
                count = 0x25;
            }
        }

        if (count != 0) {
            burstCtx[0] = 0;
            burstCtx[1] = 0;
            effectEmitImpactBurst_Metropolis(3.0f, 3.0f, moby, count, burstCtx, 0xFF);
        }
    }

    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 1;
    mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
    *(void **)(moby + MOBY_COLL_DATA) = 0;
    moby[MOBY_SUBSTATE] = 0xF;
}

/* weaponImpactBurstUpdate  272 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `randomFloatRange` in state 2 is called with a second argument the
 *            disassembly leaves in an FP register the decompiler could not attribute; the
 *            low bound `0x247c70` is certain, the high bound is not named here
 *
 * The 0x1c9e burst moby's four-state machine.
 *
 * ## A COIN FLIP WHOSE TWO ARMS ARE THE SAME CALL
 *
 * In state 2:
 *
 *     if (randomIntMod(2) == 0) emitParticleArc(k, s, moby, pos, seed, 2);
 *     else                      emitParticleArc(k, s, moby, pos, seed, 2);
 *
 * Six identical arguments on both sides. The random draw is made, tested, branched on, and
 * cannot change the outcome. It costs a call and a branch per iteration, eight iterations
 * per frame, and it must be reproduced.
 *
 * ## Three nested tests in state 1 that all fall through to the same load
 *
 * The `randomIntMod(iRam00247c44) == 0` / mode-bit / `randomIntMod(2)` tree has four exits
 * and every one of them ends with `cVar2 = pvar[0xbe]`. Only the innermost does any work
 * first. The load is emitted four times rather than once after the tree.
 *
 * ## The smoke multiplier is 0.7 in one state and 1.35 in the other
 *
 * Same flag byte `pvar[0xbe]`, opposite directions: state 1 scales the arc *down* by 0.7
 * when it is set, state 2 scales *up* by 1.35. So the flag is not "more particles" -- it
 * trades early density for late spread.
 *
 * ## State 2's one-shot fires on a strict inequality against a timer minus 4
 *
 * `(int)(fRam00247c40 - 4) < (int)pvar[0xb0]` -- a float global compared as an integer
 * against a float field also read as an integer. Both are timer counts stored in float
 * slots, so the integer compare is deliberate.
 *
 * ## State 3 is absent
 *
 * The switch has 0, 1, 2 and 4. State 3 falls to the default and does nothing, which is why
 * `weaponRewardHandleGuberEvent` can park a moby in state 3 and expect it to idle.
 */
void weaponImpactBurstUpdate_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    float axis[4];
    float normal[4];
    float up[4];
    float euler[4];
    float scale;
    char flag;
    int i;

    switch (moby[MOBY_STATE]) {
    case 0:
        weaponImpactBurstInitializePoints_Metropolis(moby);
        if ((*(unsigned int *)(pvar + 0xB4) & 0x40) == 0) {
            sharedEffectBurstCreate_Metropolis(0.45f, 0,
                                               (const float *)(moby + MOBY_POSITION),
                                               0, 2, 0, 0);
        }
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        *(float *)(pvar + 0xB0) = *(float *)0x247C3C;
        break;

    case 1:
        for (i = 0; i < 8; i++) {
            const float *point = (const float *)(pvar + 32 + i * 16);

            if (i < 3 && randomIntMod_Metropolis(*(int *)0x247C44) == 0) {
                if ((*(unsigned int *)(pvar + 0xB4) & 0x40) == 0
                    || randomIntMod_Metropolis(2) == 0) {
                    weaponImpactBurstEmitSmokePuff_Metropolis(moby, point);
                    weaponImpactBurstEmitCoreParticles_Metropolis(moby, point);
                }
            }
            flag = (char)pvar[0xBE];

            scale = *(float *)0x247C50;
            if (flag != 0) {
                scale = *(float *)0x247C50 * 0.7f;
            }
            if ((*(unsigned int *)(pvar + 0xB4) & 8) == 0
                && randomIntMod_Metropolis(2) == 0) {
                weaponImpactBurstEmitParticleArc_Metropolis(
                    *(unsigned int *)0x247C48, scale, moby, point,
                    *(short *)(pvar + 0xAC), 2);
            }
        }
        if (vaFastDecTimeInt_Metropolis(pvar + 0xB0)) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
            *(float *)(pvar + 0xB0) = *(float *)0x247C40;
        }
        break;

    case 2:
        if ((int)*(float *)0x247C40 - 4 < (int)*(float *)(pvar + 0xB0)) {
            up[0] = *(float *)(pvar + 0);
            up[1] = *(float *)(pvar + 4);
            up[2] = *(float *)(pvar + 8);
            up[3] = *(float *)(pvar + 12);
            axis[0] = *(float *)(pvar + 16);
            axis[1] = *(float *)(pvar + 20);
            axis[2] = *(float *)(pvar + 24);
            axis[3] = *(float *)(pvar + 28);

            vecCross_Metropolis(normal, axis, up);
            matrixExtractEulerLikeRotation_Metropolis(axis, euler);

            {
                float k = randomFloatRange_Metropolis(*(float *)0x247C70,
                                                      *(float *)0x247C74);
                void *fx = effectOClass0307Create_Metropolis(
                    (const float *)(moby + MOBY_POSITION), euler,
                    *(unsigned char *)0x247C7C,
                    k * *(float *)(pvar + 0xB8), *(float *)0x247C78);

                if (fx != 0) {
                    mobySetColorRgb_Metropolis(fx, *(int *)0x247C80,
                                               *(int *)0x247C84, *(int *)0x247C88);
                }
            }
        }

        scale = *(float *)0x247C68;
        if ((char)pvar[0xBE] != 0) {
            scale = *(float *)0x247C68 * 1.35f;
        }
        for (i = 7; i > -1; i--) {
            if (randomIntMod_Metropolis(*(int *)0x247C5C) == 0) {
                /* both arms are the same call */
                if (randomIntMod_Metropolis(2) == 0) {
                    weaponImpactBurstEmitParticleArc_Metropolis(
                        *(unsigned int *)0x247C60, scale, moby,
                        (const float *)(moby + MOBY_POSITION),
                        *(short *)(pvar + 0xAE), 2);
                } else {
                    weaponImpactBurstEmitParticleArc_Metropolis(
                        *(unsigned int *)0x247C60, scale, moby,
                        (const float *)(moby + MOBY_POSITION),
                        *(short *)(pvar + 0xAE), 2);
                }
            }
        }
        if (vaFastDecTimeInt_Metropolis(pvar + 0xB0)) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
            return;
        }
        break;

    case 4:
        vaMobyDeleteFunc_Metropolis(moby);
        break;

    default:
        break;
    }
}
