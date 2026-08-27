/* Team-damage objective event application and destroyed-effect lifecycle.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern float D_34F338[8];
extern int D_1A5F78;
extern int *D_2412A0;
extern float D_247BAC;
extern float D_247BB0;
extern int D_247BB4;
extern int D_247BB8;
extern int D_247BBC;
extern int D_247BC0;
extern short D_247BC4;
extern short D_247BCC;
extern short D_247BD0;
extern short D_247BD4;

extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int bytes);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern void *vaGetMissionDef_Metropolis(int index);
extern void uiShowPopupMessage_Metropolis(
    int messageId, int duration, unsigned int playerIndex);
extern void queueDeferredCallback_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void teamDamageObjectiveDestroyedEffectDrawCallback_Metropolis(
    Moby *moby);
extern void teamDamageObjectiveDestroyedEffectNoop_Metropolis(Moby *moby);
extern float dampFloatTowardTarget_Metropolis(
    float *current, float target, float rate);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05, int i06, int i07,
    int i08, int i09, int i10, int i11, int i12, int i13, int i14,
    int i15, int i16, int i17, int i18, int i19, int i20, int i21,
    int i22, int i23, int i24, int i25);

#define TE32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define TEF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))
#define TEU8(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))

/* teamDamageObjectiveHandleGuberEvent_Metropolis  128 instructions
 * contract : apply destroyed/damage packets, accumulate contributions, and notify teammates
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event payload sizes, player mission entries, and team indices are trusted
 *
 * Type zero reads eight contribution bytes, accumulates each into one global float,
 * enters state two, and forces health/destroyed. Type one reads damage plus the same
 * contribution bytes and accumulates them before any ordering test. Health changes only
 * while undestroyed and when pvar +0x84 is less than event order +4; ordered `0 < new`
 * clamps NaN to zero. A strict 10000-tick notification cooldown then scans the live,
 * repeatedly-read mission count and shows message 0x1739 to every matching team entry.
 */
void teamDamageObjectiveHandleGuberEvent_Metropolis(
    Moby *moby, void *eventPointer)
{
    unsigned char *event = (unsigned char *)eventPointer;
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int type = (unsigned int)TE32(event, 0) & 0x0Fu;

    if (type == 0) {
        unsigned char contributionBytes[8];
        int slot;

        guberEventReadBytes_Metropolis(event, contributionBytes, 8);
        for (slot = 0; slot < 8; ++slot)
            D_34F338[slot] += (float)contributionBytes[slot];
        if ((unsigned char)moby->state != 2)
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        TEF(pvars, 0x30) = 0.0f;
        TE32(pvars, 0x80) = 1;
    } else if (type == 1) {
        float damage;
        unsigned char contributionBytes[8];
        int slot;

        guberEventReadBytes_Metropolis(event, &damage, 4);
        guberEventReadBytes_Metropolis(event, contributionBytes, 8);
        for (slot = 0; slot < 8; ++slot)
            D_34F338[slot] += (float)contributionBytes[slot];

        if (TE32(pvars, 0x80) == 0 &&
            TE32(pvars, 0x84) < TE32(event, 4)) {
            float newHealth = TEF(pvars, 0x30) - damage;

            TEF(pvars, 0x30) = 0.0f < newHealth ? newHealth : 0.0f;
        }

        if (10000 < (int)((unsigned int)D_1A5F78 -
                          (unsigned int)TE32(pvars, 0x90))) {
            int playerIndex = 0;

            TE32(pvars, 0x90) = D_1A5F78;
            while (playerIndex < *D_2412A0) {
                unsigned char *player =
                    (unsigned char *)vaGetMissionDef_Metropolis(playerIndex);

                if (player != 0 &&
                    TE32(player, 0x2548) == TE32(pvars, 0x88)) {
                    uiShowPopupMessage_Metropolis(
                        0x1739, -1, TEU8(player, 0x24C9));
                }
                ++playerIndex;
            }
        }
    }
}

/* teamDamageObjectiveDestroyedEffectUpdate_Metropolis  126 instructions
 * contract : fade in/present/burst, then fade out and delete the destroyed effect
 * confidence: high
 * matchable: NO -- terminal burst uses the exact 30-argument EE stack ABI
 * risks    : pvar damping/global burst parameters and deferred callback are trusted
 *
 * State zero enters one. State one queues drawing every frame and damps +0x4c
 * toward one using rate +0x5c. At ordered fade >=1 it enters state two and emits
 * the wide burst below; the stack payload includes the old state byte (one) and
 * pvar +0x44. State two calls its retail no-op while +0x58 is ordered below one,
 * damping at globalRate/60; NaN takes the delete arm immediately.
 */
void teamDamageObjectiveDestroyedEffectUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char state = (unsigned char)moby->state;

    if (state == 0) {
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    } else if (state == 1) {
        queueDeferredCallback_Metropolis(
            teamDamageObjectiveDestroyedEffectDrawCallback_Metropolis, moby);
        dampFloatTowardTarget_Metropolis(
            (float *)(pvars + 0x4C), 1.0f, TEF(pvars, 0x5C));
        if (1.0f <= TEF(pvars, 0x4C)) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
            sharedEffectBurstCreate_Metropolis(
                D_247BB0, 0.0f, 0.0f, 2.0f,
                (const float *)(pvars + 0x20),
                0, D_247BB4, D_247BB8, D_247BBC, D_247BC0,
                (int)D_247BC4, 2,
                0, (int)D_247BCC, (int)D_247BD0, (int)D_247BD4,
                1, 0, 0, TE32(pvars, 0x44),
                0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
                0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
                0x003064FF, 0);
        }
    } else if (state == 2) {
        if (TEF(pvars, 0x58) < 1.0f) {
            teamDamageObjectiveDestroyedEffectNoop_Metropolis(moby);
            dampFloatTowardTarget_Metropolis(
                (float *)(pvars + 0x58), 1.0f,
                D_247BAC * 0.016666668f);
        } else {
            vaMobyDeleteFunc_Metropolis(moby);
        }
    }
}
