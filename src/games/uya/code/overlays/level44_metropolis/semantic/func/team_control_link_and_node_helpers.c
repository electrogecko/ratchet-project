/* Team-control linked-moby and path-node helpers.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned short **D_28EAA0; /* path-indexed instance lists */
extern int D_248618;              /* maximum path index */
extern unsigned char *D_34F4EC;  /* control-state root */
extern int D_2412AC;
extern int D_1A5F78;

extern void **mobyCallOClassHelper18_Metropolis(
    int oClass, int selector, int tableOffset);
extern int teamControlHasQueuedTeamEvent_Metropolis(Moby *moby);
extern void teamControlQueueTeamEvent_Metropolis(
    Moby *moby, int teamValue, int auxiliaryValue);
extern void soundStopHandlesForOwner_Metropolis(Moby *moby, int includeLooping);
extern int mobyIsOClass0cbe_Metropolis(Moby *moby);
extern int mobyIsOClass1a47_Metropolis(Moby *moby);
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const float *centre, int arg1, void *ignore, int arg3);
extern void mobyAnimBlendToSequence_Metropolis(
    Moby *moby, int sequence, int blendFrames, int force);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);

#define PVAR32(pvars, offset) (*(int *)((pvars) + (offset)))
#define PVAR16(pvars, offset) (*(short *)((pvars) + (offset)))
#define PVARF(pvars, offset)  (*(float *)((pvars) + (offset)))
#define MOBYU8(moby, offset)  (*(unsigned char *)((unsigned char *)(moby) + (offset)))
#define MOBYU16(moby, offset) (*(unsigned short *)((unsigned char *)(moby) + (offset)))
#define MOBYPTR(moby, offset) (*(void **)((unsigned char *)(moby) + (offset)))

/* teamControlNotifyLinkedMobies  59 instructions
 * contract : invoke one of two class callbacks for each valid linked moby index
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all nonnegative indices are trusted; helper records and their first
 *            callback slot are used without type or target validation
 *
 * Exactly eight indices at pvars +0x00 are visited.  Selector 0x04027571 is the
 * normal notification and 0x04027572 the cleanup variant; lookup always carries
 * the otherwise hidden third argument 4.  Callback arguments are target moby,
 * team value, and the team-control moby.
 */
void teamControlNotifyLinkedMobies_Metropolis(
    Moby *moby, int teamValue, int useCleanupCallback)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int index;

    for (index = 0; index < 8; ++index) {
        int linkedIndex = PVAR32(pvars, index * 4);

        if (linkedIndex >= 0) {
            Moby *linked = &vaBEGIN_MOBY_PTR_Metropolis[linkedIndex];
            void **helper = mobyCallOClassHelper18_Metropolis(
                linked->oClass,
                useCleanupCallback != 0 ? 0x04027572 : 0x04027571,
                4);

            if (helper != 0) {
                void (*callback)(Moby *, int, Moby *) =
                    (void (*)(Moby *, int, Moby *))helper[0];

                callback(linked, teamValue, moby);
            }
        }
    }
}

/* teamControlPollLinkedSwitch  59 instructions
 * contract : mirror a linked switch's binary state through a queued team event
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the linked moby's pvar is trusted; only exact 0.0/1.0 switch values
 *            are actionable, and NaN therefore follows the no-op path
 *
 * Polling requires non-master mode, pendingTeamValue zero, and a valid link.
 * A state change relative to controlRoot[slot]+0xa8 queues one event only when
 * no team event is already queued; the linked pvar's +0x5c word is forwarded.
 */
void teamControlPollLinkedSwitch_Metropolis(Moby *moby, int masterMode)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int linkedIndex;

    if (masterMode != 0 || PVAR32(pvars, 0x20) != 0)
        return;

    linkedIndex = PVAR32(pvars, 0x3C);
    if (linkedIndex >= 0) {
        Moby *linked = &vaBEGIN_MOBY_PTR_Metropolis[linkedIndex];
        unsigned char *linkedPvars = (unsigned char *)linked->pVar;
        float switchState = *(float *)linkedPvars;

        if (switchState == 0.0f || switchState == 1.0f) {
            int teamValue = switchState == 1.0f;
            int controlSlot = PVAR32(pvars, 0x2C);
            int currentValue =
                *(int *)(D_34F4EC + controlSlot * 4 + 0xA8);

            if (currentValue != teamValue &&
                !teamControlHasQueuedTeamEvent_Metropolis(moby)) {
                teamControlQueueTeamEvent_Metropolis(
                    moby, teamValue, PVAR32(linkedPvars, 0x5C));
            }
        }
    }
}

/* teamControlResetNodeMobyState  71 instructions
 * contract : restore one node/turret pair and reset its targeting runtime state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pairedTurret at pvars +0x258 is unconditionally dereferenced; the
 *            linked-control class probes are side-effect-only and their result
 *            is deliberately discarded
 *
 * The node restores collision/mode bit 0x1000 from pClass while clearing 0x41;
 * its paired turret instead enables 0x41, clears 0x1000, and disables collision.
 * Target state at +0x200..+0x224 is reset, health becomes signed maxHealth, and
 * the optional linked control is probed as 0xcbe then 0x1a47.
 */
void teamControlResetNodeMobyState_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *pclass = (unsigned char *)moby->pClass;
    Moby *paired = *(Moby **)(pvars + 0x258);
    unsigned short mode = MOBYU16(moby, 0x34) & 0xFFBEu;
    int linkedIndex;

    MOBYU16(moby, 0x34) = mode;
    MOBYU16(moby, 0x34) = mode | (*(unsigned short *)(pclass + 0x44) & 0x1000u);
    MOBYPTR(moby, 0x98) = *(void **)(pclass + 0x10);

    MOBYU16(paired, 0x34) |= 0x0041u;
    MOBYU16(paired, 0x34) &= 0xEFFFu;
    MOBYPTR(paired, 0x98) = 0;
    soundStopHandlesForOwner_Metropolis(paired, 1);

    MOBYU8(moby, 0xA8) = 0xFF;
    PVAR32(pvars, 0x204) = 0;
    PVAR32(pvars, 0x208) = D_1A5F78;
    PVAR32(pvars, 0x200) = -1;
    PVAR32(pvars, 0x224) = D_2412AC + 60;
    PVAR32(pvars, 0x220) = 0;
    PVARF(pvars, 0x30) = (float)PVAR16(pvars, 0x34);

    linkedIndex = PVAR32(pvars, 0x24C);
    if (linkedIndex >= 0) {
        Moby *linked = &vaBEGIN_MOBY_PTR_Metropolis[linkedIndex];

        if (!mobyIsOClass0cbe_Metropolis(linked))
            (void)mobyIsOClass1a47_Metropolis(linked);
    }
}

/* teamControlActivatePathNode  116 instructions
 * contract : disable, collision-test, reset, and state each node in one path list
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : path table lookup occurs before low-byte/range validation; the team
 *            value argument is unused, and list indices are trusted
 *
 * Every listed node and optional paired turret has collision disabled, mode 0x41
 * enabled, mode 0x1000 cleared, and sounds stopped.  A clear 0.75-radius sphere
 * test restores node state, then chooses active state 1 or vehicle-target state 3;
 * overlap selects state 9.  A negative processed list word terminates traversal.
 */
void teamControlActivatePathNode_Metropolis(int pathIndex, int teamValue)
{
    unsigned short *first;
    unsigned short *cursor;

    (void)teamValue;
    if (pathIndex == 0xFF)
        return;

    first = D_28EAA0[pathIndex];
    cursor = first;
    if ((pathIndex & 0xFF) == 0xFF || pathIndex > D_248618 || cursor == 0)
        return;

    for (;;) {
        unsigned int mobyIndex = *cursor & 0x7FFFu;
        Moby *moby = &vaBEGIN_MOBY_PTR_Metropolis[mobyIndex];
        unsigned char *pvars;
        Moby *paired;

        if (moby == 0)
            return;

        MOBYPTR(moby, 0x98) = 0;
        MOBYU16(moby, 0x34) =
            (MOBYU16(moby, 0x34) | 0x0041u) & 0xEFFFu;
        soundStopHandlesForOwner_Metropolis(moby, 1);

        pvars = (unsigned char *)moby->pVar;
        paired = *(Moby **)(pvars + 0x258);
        if (paired != 0) {
            MOBYU16(paired, 0x34) |= 0x0041u;
            MOBYU16(paired, 0x34) &= 0xEFFFu;
            MOBYPTR(paired, 0x98) = 0;
            soundStopHandlesForOwner_Metropolis(paired, 1);
        }

        if (vaCollMobysSphereFix_Metropolis(
                0.75f, moby->position, 1, 0, 0) == 0) {
            teamControlResetNodeMobyState_Metropolis(moby);
            if (PVAR32(pvars, 0x230) == 0) {
                if (MOBYU8(moby, 0x43) != 0)
                    mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 1);
                *(float *)((unsigned char *)moby + 0x48) = 1.0f;
                mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
            } else {
                mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
            }
        } else {
            mobySetStateAndRememberPrevious_Metropolis(moby, 9, -1);
        }

        ++cursor;
        if ((pathIndex & 0xFF) == 0xFF ||
            pathIndex > D_248618 || cursor == 0) {
            return;
        }
        if ((short)cursor[-1] < 0 && cursor != first)
            return;
    }
}
