/* Family-two local ownership and moby state latch (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_family2LocalOwnerHost_Metropolis;                               /* 0x1a5e58 */

#define MOBY_GUBER               0x90
#define GUBER_LOCAL_STATE_LATCH  0x30
#define GUBER_LOCAL_OWNER_HOST   0x3C
#define GUBER_LOCAL_SEQUENCE     0x40

/* family2MobyGetLocalStateLatch  28 bytes / 7 instructions
 * contract : (moby) -> raw unsigned latch byte, or zero without a guber
 * confidence: high -- null split, unsigned byte load, and both return delay slots are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : +0x30 overlaps a larger legacy field name; only this byte's role is established here
 *
 * ## THE GETTER RETURNS THE RAW BYTE, NOT A NORMALIZED BOOLEAN
 *
 * Callers use truthiness, but retail executes `lbu` in the return delay slot. Values above one are
 * preserved. A null guber returns zero.
 */
int family2MobyGetLocalStateLatch_Metropolis(unsigned char *moby)
{
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    if (guber == 0)
        return 0;
    return *(unsigned char *)(guber + GUBER_LOCAL_STATE_LATCH);
}

/* family2MobySetLocalStateLatch  48 bytes / 12 instructions
 * contract : (moby,sequence) -> success
 * confidence: high -- null exit, byte store, owner/sequence order, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sequence remains protocol-neutral pending packet reconstruction
 *
 * A present guber receives latch one, the caller's sequence at +0x40, and the current global local
 * owner at +0x3c. The owner global is loaded after the latch store; null performs no writes.
 */
int family2MobySetLocalStateLatch_Metropolis(
    unsigned char *moby, int sequence)
{
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    if (guber == 0)
        return 0;
    *(unsigned char *)(guber + GUBER_LOCAL_STATE_LATCH) = 1;
    *(int *)(guber + GUBER_LOCAL_SEQUENCE) = sequence;
    *(int *)(guber + GUBER_LOCAL_OWNER_HOST) =
        g_family2LocalOwnerHost_Metropolis;
    return 1;
}

/* family2MobyClearLocalStateLatch  36 bytes / 9 instructions
 * contract : (moby,ownerHost,sequence) -> success
 * confidence: high -- branch-likely store, all three mutations, and returns are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none beyond the neutral protocol field names
 *
 * Retail's nonnull branch is likely: its delay slot writes sequence +0x40 only on that path. It
 * then writes the supplied owner and clears the latch. Null returns zero without touching memory.
 */
int family2MobyClearLocalStateLatch_Metropolis(
    unsigned char *moby, int ownerHost, int sequence)
{
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    if (guber == 0)
        return 0;
    *(int *)(guber + GUBER_LOCAL_SEQUENCE) = sequence;
    *(int *)(guber + GUBER_LOCAL_OWNER_HOST) = ownerHost;
    *(unsigned char *)(guber + GUBER_LOCAL_STATE_LATCH) = 0;
    return 1;
}

/* family2ObjectIsLocalOwner  24 bytes / 6 instructions
 * contract : (object) -> whether object +4 equals the current local owner host
 * confidence: high -- load, global load, xor, and unsigned-zero test are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : object layout is shared packet/object state and remains otherwise untyped
 */
int family2ObjectIsLocalOwner_Metropolis(const unsigned char *object)
{
    return *(const int *)(object + 4) == g_family2LocalOwnerHost_Metropolis;
}
