/* Gatling-turret suppression, event, visual, player-target, and damage helpers.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern int D_249A74;
extern unsigned char *D_2417C0;
extern float D_2478E4;
extern float D_2478E8;
extern float D_2478F0;
extern float D_2478F4;
extern float D_2478F8;
extern int D_2478FC;
extern int D_247900;
extern unsigned char D_247908[3];
extern int D_2478DC;
extern int D_2478E0;
extern int D_2478EC;

extern void gatlingTurretClearTargetSuppression_Metropolis(Moby *moby);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern int playerIsActiveOrRecentlyUpdated_Metropolis(void *player);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern void *guberEventFindQueuedForMoby_Metropolis(
    Moby *moby, int type, int includePending);
extern void *guberEventCreateForMoby_Metropolis(
    Moby *moby, int type, int arg2, int timing);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int size);
extern void guberEventSetTiming_Metropolis(
    void *event, int initialDelay, int repeatDelay);
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void metropolisRecoveredDirectCall_00450b28(
    float phase, const float *transform, int texture,
    unsigned int color, int mode, int enabled);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern int gatlingTurretTargetLineBlocked_Metropolis(
    const float *origin, const float *target, const float *targetObject);
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern int vaMobyGetDamageFunc_Metropolis(Moby *moby, int mask, int arg2);
extern void mobyEffectQueryStateValue_Metropolis(Moby *moby, int damageRecord);
extern void *vaGetDamager_Metropolis(void);
extern void mobyStartColorPulse_Metropolis(Moby *moby, void *pulse);

#define GTP32(pvars, offset) (*(int *)((pvars) + (offset)))
#define GTP16(pvars, offset) (*(short *)((pvars) + (offset)))
#define GTPF(pvars, offset)  (*(float *)((pvars) + (offset)))
#define MOBYPTR(moby, offset) (*(void **)((unsigned char *)(moby) + (offset)))
#define MOBYU8(moby, offset) (*(unsigned char *)((unsigned char *)(moby) + (offset)))

/* gatlingTurretRefreshTargetSuppression  76 instructions
 * contract : derive suppression from the target guber family and state the turret
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : missing/unknown guber objects remain valid by default; type-three
 *            probes may call the player predicate with a null first pointer
 *
 * Handle -1 clears suppression immediately. Type-zero targets use their own
 * active predicate; type-three targets OR the predicates of +0x2d8 and +0x2dc
 * when either exists. First suppression transitions turret states 2/3 to state 4;
 * renewed validity clears suppression through the shared helper.
 */
void gatlingTurretRefreshTargetSuppression_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int handle = GTP32(pvars, 0x220);
    int valid = 1;

    if (handle == -1) {
        gatlingTurretClearTargetSuppression_Metropolis(moby);
        return;
    }

    {
        unsigned char *object = (unsigned char *)vaGuberGetObjectByUID_Metropolis(handle);

        if (object != 0) {
            int type = object[3] & 0x0F;

            if (type == 0) {
                valid = playerIsActiveOrRecentlyUpdated_Metropolis(object);
            } else if (type == 3 &&
                       (*(void **)(object + 0x2D8) != 0 ||
                        *(int *)(object + 0x2DC) != 0)) {
                int first = playerIsActiveOrRecentlyUpdated_Metropolis(
                    *(void **)(object + 0x2D8));
                int second = playerIsActiveOrRecentlyUpdated_Metropolis(
                    *(void **)(object + 0x2DC));

                valid = first != 0 || second != 0;
            }
        }
    }

    if (!valid) {
        if (GTP32(pvars, 0x2A0) == 0) {
            GTP32(pvars, 0x2A0) = 1;
            if ((unsigned int)(moby->state - 2) < 2u)
                mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
        }
    } else if (GTP32(pvars, 0x2A0) != 0) {
        gatlingTurretClearTargetSuppression_Metropolis(moby);
    }
}

/* gatlingTurretQueueDamageEvent  71 instructions
 * contract : create/replace one queued type-two damage payload and retime it
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event allocation and eight contribution bytes are trusted; threshold
 *            uses signed maxHealth converted to float
 *
 * An existing event resets payload cursor +0x54 and overwrites its first twelve
 * bytes. A new event is created with timing 250 and receives the same float plus
 * eight contribution bytes. Damage at least five percent of max health makes the
 * event immediate; smaller damage retains a 250/250 timing pair.
 */
void gatlingTurretQueueDamageEvent_Metropolis(
    float damageAmount, Moby *moby, const void *contributionBytes)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    void *event = guberEventFindQueuedForMoby_Metropolis(moby, 2, 1);

    if (event == 0) {
        event = guberEventCreateForMoby_Metropolis(moby, 2, 0, 250);
    } else {
        *(unsigned char *)((unsigned char *)event + 0x54) = 0;
    }

    guberEventWriteBytes_Metropolis(event, &damageAmount, 4);
    guberEventWriteBytes_Metropolis(event, contributionBytes, 8);
    if ((float)GTP16(pvars, 0x34) * 0.05f <= damageAmount)
        guberEventSetTiming_Metropolis(event, 0, 250);
    else
        guberEventSetTiming_Metropolis(event, 250, 250);
}

/* gatlingTurretUpdateTargetingVisuals  119 instructions
 * contract : animate alpha and emit the turret's paired targeting visuals
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : alpha is shifted into the high color byte without masking; both
 *            recovered draw calls trust a 0x40-byte scaled transform on stack
 *
 * Phase advances and wraps once at 7.0. The three rotation rows are independently
 * scaled while position remains unchanged. Alpha rises when no target or while
 * suppressed, falls for a live target, and clamps to 0..max. A moby flag at +0xbe
 * overrides red/blue to 255/128 before two otherwise parallel draw calls.
 */
void gatlingTurretUpdateTargetingVisuals_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    float transform[16];
    unsigned char firstRgb[3];
    unsigned char secondRgb[3];
    int alpha = GTP32(pvars, 0x23C);
    unsigned int firstColor;
    unsigned int secondColor;

    D_2478E4 += D_2478E8;
    if (D_2478E4 >= 7.0f)
        D_2478E4 -= 7.0f;

    memCopy_Metropolis(transform, (unsigned char *)moby + 0xC0, 0x30);
    memCopy_Metropolis(&transform[12], moby->position, 0x10);
    vecScale_Metropolis(D_2478F8, &transform[0], &transform[0]);
    vecScale_Metropolis(D_2478F4, &transform[4], &transform[4]);
    vecScale_Metropolis(D_2478F0, &transform[8], &transform[8]);

    if (GTP32(pvars, 0x230) == 0 || GTP32(pvars, 0x2A0) != 0) {
        if (alpha < D_2478FC)
            alpha += D_247900;
    } else if (alpha > 0) {
        alpha -= D_247900;
    }
    if (alpha > D_2478FC)
        alpha = D_2478FC;
    if (alpha < 0)
        alpha = 0;
    GTP32(pvars, 0x23C) = alpha;

    firstRgb[0] = secondRgb[0] = D_247908[0];
    firstRgb[1] = secondRgb[1] = D_247908[1];
    firstRgb[2] = secondRgb[2] = D_247908[2];
    if ((MOBYU8(moby, 0xBE) & 8) != 0) {
        firstRgb[0] = secondRgb[0] = 0xFF;
        firstRgb[2] = secondRgb[2] = 0x80;
    }

    firstColor = ((unsigned int)alpha << 24)
        | ((unsigned int)firstRgb[2] << 16)
        | ((unsigned int)firstRgb[1] << 8) | firstRgb[0];
    secondColor = ((unsigned int)alpha << 24)
        | ((unsigned int)secondRgb[2] << 16)
        | ((unsigned int)secondRgb[1] << 8) | secondRgb[0];
    metropolisRecoveredDirectCall_00450b28(
        D_2478E4, transform, D_2478DC, firstColor, D_2478EC, 1);
    metropolisRecoveredDirectCall_00450b28(
        D_2478E4, transform, D_2478E0, secondColor, D_2478EC, 1);
}

/* gatlingTurretFindClosestPlayerTarget  87 instructions
 * contract : return the closest visible player/vehicle target object in radius
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player target pointers are trusted; return is the +0x2524 object (or
 *            vehicle +0x2d0 object), not the player structure
 *
 * Eight players are filtered by owner/team and active state. Their selected
 * object's XYZ are converted from fixed units by 1/1024, compared by squared
 * distance, and line-tested only when closer. The turret's collision pointer is
 * cleared for that test and restored from pClass +0x10 afterward.
 */
void *gatlingTurretFindClosestPlayerTarget_Metropolis(
    Moby *moby, void *pvarsPointer, const float *jointPosition)
{
    unsigned char *pvars = (unsigned char *)pvarsPointer;
    float closestDistance = GTPF(pvars, 0x254) * GTPF(pvars, 0x254);
    void *closest = 0;
    int index;

    for (index = 0; index < 8; ++index) {
        unsigned char *player = vaPlayerStructArray_Metropolis[index];

        if (player != 0 &&
            *(int *)(player + 0x2548) != GTP32(pvars, 0x27C) &&
            playerIsActiveOrRecentlyUpdated_Metropolis(player)) {
            unsigned char *vehicle = *(unsigned char **)(player + 0x2528);
            float *targetObject = *(float **)(player + 0x2524);
            float targetPosition[4];
            float distance;

            if (vehicle != 0)
                targetObject = *(float **)(vehicle + 0x2D0);
            targetPosition[0] = targetObject[0] * 0.0009765625f;
            targetPosition[1] = targetObject[1] * 0.0009765625f;
            targetPosition[2] = targetObject[2] * 0.0009765625f;
            targetPosition[3] = 0.0f;
            distance = vecDistanceSquared_Metropolis(
                jointPosition, targetPosition);

            if (distance < closestDistance) {
                MOBYPTR(moby, 0x98) = 0;
                if (!gatlingTurretTargetLineBlocked_Metropolis(
                        jointPosition, targetPosition, targetObject)) {
                    closestDistance = distance;
                    closest = targetObject;
                }
                MOBYPTR(moby, 0x98) =
                    *(void **)((unsigned char *)moby->pClass + 0x10);
            }
        }
    }
    return closest;
}

/* gatlingTurretUpdateDamageTarget  60 instructions
 * contract : process one eligible damage record and trigger a conditional pulse
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the damager's +0x14 vtable and +0x1c callback are trusted; a null
 *            damager deliberately leaves pulse eligibility true
 *
 * Processing is skipped for a missing guber or the excluded object at 0x249a74.
 * A damage query/state side effect always runs for an eligible object. Active
 * damage with +0x20 and config +0x18e clear may pulse only while target exists and
 * suppression is clear; a damager callback vetoes by returning true. Collision
 * damage is reset to 0xff after every eligible-object pass.
 */
void gatlingTurretUpdateDamageTarget_Metropolis(Moby *moby)
{
    unsigned char *guber = (unsigned char *)vaGuberGetObjectByMoby_Metropolis(moby);
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (guber != 0 && *(int *)(guber + 4) != D_249A74) {
        int damageRecord = vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);

        mobyEffectQueryStateValue_Metropolis(moby, damageRecord);
        if (damageRecord != 0 && *(int *)(damageRecord + 0x20) != 0 &&
            *(char *)(D_2417C0 + 0x18E) == 0) {
            unsigned char *damager = (unsigned char *)vaGetDamager_Metropolis();
            int shouldPulse = 0;

            if (GTP32(pvars, 0x230) != 0)
                shouldPulse = GTP32(pvars, 0x2A0) == 0;
            if (shouldPulse && damager != 0) {
                unsigned char *vtable = *(unsigned char **)(damager + 0x14);
                int (*allowsTeam)(void *, int) =
                    *(int (**)(void *, int))(vtable + 0x1C);

                shouldPulse =
                    (allowsTeam(damager, GTP32(pvars, 0x27C)) ^ 1) & 0xFF;
            }
            if (shouldPulse)
                mobyStartColorPulse_Metropolis(moby, pvars + 0x70);
        }
        MOBYU8(moby, 0xA8) = 0xFF;
    }
}
