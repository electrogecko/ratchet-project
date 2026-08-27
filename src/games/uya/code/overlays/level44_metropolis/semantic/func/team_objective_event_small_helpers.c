/* Team-control and team-damage objective event helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc */
extern unsigned char *g_matchTeamControlTable;     /* 0x34f4ec */
extern void *g_localGuberOwner_Metropolis;         /* 0x249a74 */

extern int mobyIsOClass0cbe_Metropolis(Moby *moby);
extern int mobyIsOClass1a47_Metropolis(Moby *moby);
extern void *guberEventCreateForMoby_Metropolis(
    Moby *moby, int kind, int arg2, int priority);
extern void *guberEventFindQueuedForMoby_Metropolis(
    Moby *moby, int kind, int requirePending);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int bytes);
extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int bytes);
extern void guberEventRemoveQueued_Metropolis(void *event);
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern void *vaMobyGetDamageFunc_Metropolis(
    Moby *moby, int mask, int mode);
extern float mobyEffectQueryStateValue_Metropolis(
    Moby *moby, void *damage);
extern void *vaGetDamager_Metropolis(void *damageSource);
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);
extern void mobyStartColorPulse_Metropolis(
    Moby *moby, void *pulseState);

/* teamControlQueueTeamEvent_Metropolis  28 instructions
 * contract : create a kind-zero priority-250 event and append team/aux words as
 *            two distinct four-byte writes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event allocation is trusted and a null result is still written through
 *
 * ## SECOND SOURCE ADDRESS IS STACK-BASE OR FOUR, PRESERVING RETAIL'S ORI FORM
 */
void teamControlQueueTeamEvent_Metropolis(
    Moby *moby, int teamValue, int auxiliaryValue)
{
    int payload[2];
    void *event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);

    payload[0] = teamValue;
    guberEventWriteBytes_Metropolis(event, payload, 4);
    payload[1] = auxiliaryValue;
    guberEventWriteBytes_Metropolis(
        event, (const void *)((uintptr_t)payload | 4u), 4);
}

/* nodeOrTurretGetLinkedTeamValue_Metropolis  52 instructions
 * contract : resolve pvar +0x24c to a linked moby, then read the 0cbe team lane
 *            at table +0x88 or the 1a47 lane at +0xa8; otherwise return -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nonnegative moby index, linked pvar, class index, and table are unchecked
 *
 * ## OCLASS 0CBE INDEXES LINKED PVAR +1C; OCLASS 1A47 INDEXES +2C
 */
int nodeOrTurretGetLinkedTeamValue_Metropolis(const void *pvarsInput)
{
    const unsigned char *pvars = (const unsigned char *)pvarsInput;
    int linkedIndex = *(const int *)(pvars + 0x24C);
    unsigned char *linked;
    unsigned char *linkedPvars;
    int classIndex;

    if (linkedIndex < 0)
        return -1;
    linked = vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100;
    if (mobyIsOClass0cbe_Metropolis((Moby *)linked)) {
        linkedPvars = *(unsigned char **)(linked + 0x68);
        classIndex = *(int *)(linkedPvars + 0x1C);
        return *(int *)(g_matchTeamControlTable + 0x88 + classIndex * 4);
    }
    if (mobyIsOClass1a47_Metropolis((Moby *)linked)) {
        linkedPvars = *(unsigned char **)(linked + 0x68);
        classIndex = *(int *)(linkedPvars + 0x2C);
        return *(int *)(g_matchTeamControlTable + 0xA8 + classIndex * 4);
    }
    return -1;
}

/* teamDamageObjectiveReadPendingDamageEvent_Metropolis  26 instructions
 * contract : find pending kind one, reset payload cursor +0x54, read a float and
 *            eight contribution bytes, and return damage (zero when absent)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : contribution destination and event payload lengths are trusted
 *
 * ## EVENT ABSENCE LEAVES CONTRIBUTION BYTES UNTOUCHED BUT RETURNS 0.0
 */
float teamDamageObjectiveReadPendingDamageEvent_Metropolis(
    Moby *moby, void *contributionBytes)
{
    float damage = 0.0f;
    unsigned char *event = (unsigned char *)
        guberEventFindQueuedForMoby_Metropolis(moby, 1, 1);

    if (event != 0) {
        event[0x54] = 0;
        guberEventReadBytes_Metropolis(event, &damage, 4);
        guberEventReadBytes_Metropolis(event, contributionBytes, 8);
    }
    return damage;
}

/* teamDamageObjectiveQueueDestroyedEvent_Metropolis  31 instructions
 * contract : create kind-zero destruction event with eight contribution bytes,
 *            then remove a queued kind-one event only when its +0x55 byte is set
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : created event and contribution source are trusted
 *
 * ## FIND USES REQUIRE-PENDING ZERO; REMOVAL STILL TESTS THE LIVE +0X55 BYTE
 */
void teamDamageObjectiveQueueDestroyedEvent_Metropolis(
    Moby *moby, const void *contributionBytes)
{
    void *created = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    unsigned char *queued;

    guberEventWriteBytes_Metropolis(created, contributionBytes, 8);
    queued = (unsigned char *)
        guberEventFindQueuedForMoby_Metropolis(moby, 1, 0);
    if (queued != 0 && queued[0x55] != 0)
        guberEventRemoveQueued_Metropolis(queued);
}

/* teamDamageObjectiveApplyLocalDamageFeedback_Metropolis  53 instructions
 * contract : for a non-local-owned objective, consume mask-0x10000 damage state,
 *            conditionally play sound/pulse feedback, and clear moby byte +0xa8
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : guber/damage/damager/vtable and pvar storage follow engine contracts
 *
 * ## VAGetDamager RECEIVES DAMAGE +0X20; GHIDRA DROPPED THAT ARGUMENT
 */
void teamDamageObjectiveApplyLocalDamageFeedback_Metropolis(Moby *moby)
{
    unsigned char *guber =
        (unsigned char *)vaGuberGetObjectByMoby_Metropolis(moby);
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (guber != 0 && *(void **)(guber + 4) != g_localGuberOwner_Metropolis) {
        unsigned char *damage = (unsigned char *)
            vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);

        (void)mobyEffectQueryStateValue_Metropolis(moby, damage);
        if (damage != 0) {
            void *damageSource = *(void **)(damage + 0x20);

            if (damageSource == 0) {
                *(unsigned char *)((unsigned char *)moby + 0xA8) = 0xFF;
                return;
            }
            {
                unsigned char *damager =
                    (unsigned char *)vaGetDamager_Metropolis(damageSource);
                int accept = 1;

                if (damager != 0) {
                    int (*reject)(void *, int) =
                        *(int (**)(void *, int))(
                            *(unsigned char **)(damager + 0x14) + 0x1C);

                    accept = reject(damager, *(int *)(pvars + 0x88)) ^ 1;
                }
                if (accept != 0) {
                    vaSoundMobyPlayFunc_Metropolis(2, 0, moby);
                    mobyStartColorPulse_Metropolis(moby, pvars + 0x70);
                }
            }
        }
        *(unsigned char *)((unsigned char *)moby + 0xA8) = 0xFF;
    }
}
