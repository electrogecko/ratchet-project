/* Team-damage objective damage-event aggregation and authoritative callback.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern void *guberEventFindQueuedForMoby_Metropolis(
    Moby *moby, int type, int includePending);
extern void *guberEventCreateForMoby_Metropolis(
    Moby *moby, int type, int argument, int priority);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int bytes);
extern void guberEventSetTiming_Metropolis(
    void *event, int initialDelay, int repeatDelay);
extern void *vaMobyGetDamageFunc_Metropolis(
    Moby *moby, int mask, int peek);
extern float mobyEffectQueryStateValue_Metropolis(
    Moby *moby, void *damageRecord);
extern void *vaGetDamager_Metropolis(void);
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);
extern void memFill32_Metropolis(
    void *destination, unsigned int value, int bytes);
extern float teamDamageObjectiveReadPendingDamageEvent_Metropolis(
    Moby *moby, void *contributionBytes);
extern void mobyStartColorPulse_Metropolis(Moby *moby, void *pulse);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern int teamDamageObjectiveHasQueuedDestroyedEvent_Metropolis(Moby *moby);
extern void teamDamageObjectiveQueueDestroyedEvent_Metropolis(
    Moby *moby, const void *contributionBytes);

#define TD32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define TD16(base, offset) (*(short *)((unsigned char *)(base) + (offset)))
#define TDF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))
#define TDP(base, offset)  (*(void **)((unsigned char *)(base) + (offset)))
#define TDU8(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))

/* teamDamageObjectiveQueueDamageEvent_Metropolis  71 instructions
 * contract : create/overwrite the queued type-one aggregate and choose its timing
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event allocation and the eight-byte contribution payload are trusted
 *
 * An existing event has payload cursor +0x54 reset before the float/eight-byte
 * overwrite. A new priority-250 event receives the same payload through a separate
 * stack slot. Damage at least ten percent of signed maxHealth is immediate; all
 * other values, including unordered NaN, retain a 250/250 timing pair.
 */
void teamDamageObjectiveQueueDamageEvent_Metropolis(
    float damageAmount, Moby *moby, const void *contributionBytes)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *event = (unsigned char *)
        guberEventFindQueuedForMoby_Metropolis(moby, 1, 1);

    if (event == 0) {
        event = (unsigned char *)
            guberEventCreateForMoby_Metropolis(moby, 1, 0, 250);
    } else {
        event[0x54] = 0;
    }
    guberEventWriteBytes_Metropolis(event, &damageAmount, 4);
    guberEventWriteBytes_Metropolis(event, contributionBytes, 8);
    if ((float)TD16(pvars, 0x34) * 0.1f <= damageAmount)
        guberEventSetTiming_Metropolis(event, 0, 250);
    else
        guberEventSetTiming_Metropolis(event, 250, 250);
}

/* teamDamageObjectiveDamageCallback_Metropolis  114 instructions
 * contract : accept hostile damage, aggregate contribution bytes, and queue health/death state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vtable callback and player contribution index are unchecked; byte
 *            contribution addition wraps; prospective health is not stored here
 *
 * Only master mode zero and an undestroyed objective run. A null damager is allowed;
 * otherwise vtable +0x1c is inverted as `(result^1)&0xff`. Accepted hits play sound
 * two, merge the pending type-one payload, pulse color, and credit only family-zero
 * damagers using explicit trunc.w.s. Damage source +0x20 is reloaded after callbacks.
 * Retail clamps with ordered `0 < value`, so NaN becomes lethal zero. Lethal damage
 * enters state two and queues destruction once; nonlethal damage is requeued. Every
 * ordinary callback exit resets collDamage to 0xff.
 */
void teamDamageObjectiveDamageCallback_Metropolis(
    Moby *moby, int masterMode)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (masterMode == 0 && TD32(pvars, 0x80) == 0) {
        unsigned char *damageRecord = (unsigned char *)
            vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);
        float damage =
            mobyEffectQueryStateValue_Metropolis(moby, damageRecord);

        if (damageRecord != 0 && TDP(damageRecord, 0x20) != 0) {
            unsigned char *damager =
                (unsigned char *)vaGetDamager_Metropolis();
            int allowed = 1;

            if (damager != 0) {
                unsigned char *vtable =
                    (unsigned char *)TDP(damager, 0x14);
                int (*allowsTeam)(void *, int) =
                    *(int (**)(void *, int))(vtable + 0x1C);

                allowed =
                    (allowsTeam(damager, TD32(pvars, 0x88)) ^ 1) & 0xFF;
            }
            if (allowed != 0) {
                unsigned char contributionBytes[8];
                unsigned char *contributionOwner = 0;
                float pendingDamage;

                vaSoundMobyPlayFunc_Metropolis(2, 0, moby);
                if (damager != 0 && (damager[3] & 0x0F) == 0)
                    contributionOwner = damager;
                memFill32_Metropolis(contributionBytes, 0, 8);
                pendingDamage =
                    teamDamageObjectiveReadPendingDamageEvent_Metropolis(
                        moby, contributionBytes);
                mobyStartColorPulse_Metropolis(moby, pvars + 0x70);

                if (contributionOwner != 0) {
                    int slot = TD32(contributionOwner, 0x2544);

                    contributionBytes[slot] =
                        (unsigned char)(contributionBytes[slot] + (int)damage);
                }

                /* Retail deliberately reloads this field after sound/pulse calls. */
                if (TDP(damageRecord, 0x20) != 0) {
                    float totalDamage = damage + pendingDamage;
                    float prospective = TDF(pvars, 0x30) - totalDamage;
                    float clamped = 0.0f < prospective ? prospective : 0.0f;

                    if (clamped == 0.0f) {
                        mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
                        if (!teamDamageObjectiveHasQueuedDestroyedEvent_Metropolis(moby)) {
                            teamDamageObjectiveQueueDestroyedEvent_Metropolis(
                                moby, contributionBytes);
                        }
                    } else {
                        teamDamageObjectiveQueueDamageEvent_Metropolis(
                            totalDamage, moby, contributionBytes);
                    }
                }
            }
        }
        TDU8(moby, 0xA8) = 0xFF;
    }
}
