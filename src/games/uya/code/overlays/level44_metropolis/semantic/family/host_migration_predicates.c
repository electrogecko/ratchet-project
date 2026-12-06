/* Family-two host ownership predicates (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_family2LocalOwnerHost_Metropolis;                         /* 0x1a5e58 */
extern int g_family2HostCount_Metropolis;                              /* 0x1a5f7c */
extern int guberIsHostInSessionList_Metropolis(int host);              /* 0x4e0c28 */

int family2HostShouldMigrateToLocal_Metropolis(int host);

/* family2HostIsLocalOrMigratable  92 bytes / 23 instructions
 * contract : (host) -> one when local owns it or wins migration, otherwise zero
 * confidence: high -- signed remainder, local test, live-host veto, and migration call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : host-count zero retains the retail divide fault; negative inputs retain signed remainder behavior
 *
 * The stored host is first reduced modulo the current host count. A local remainder succeeds
 * immediately. A still-connected remote host vetoes migration; only an absent host is submitted
 * to the deterministic successor scan below.
 */
int family2HostIsLocalOrMigratable_Metropolis(int host)
{
    int normalizedHost = host % g_family2HostCount_Metropolis;

    if (normalizedHost == g_family2LocalOwnerHost_Metropolis)
        return 1;
    if (guberIsHostInSessionList_Metropolis(normalizedHost))
        return 0;
    return family2HostShouldMigrateToLocal_Metropolis(normalizedHost);
}

/* family2HostShouldMigrateToLocal  124 bytes / 31 instructions
 * contract : (absent host) -> one iff local is the first eligible successor, otherwise zero
 * confidence: high -- initial veto, eight-host wrap, comparison order, duplicate probe, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callers are expected to supply host IDs in zero through seven; out-of-range values may not terminate
 *
 * ## MIGRATION USES THE FIRST LIVE SUCCESSOR IN AN EIGHT-HOST RING
 *
 * Retail walks forward from the abandoned host, wrapping at eight. Local wins if encountered
 * before another connected host. Encountering a connected candidate performs the session-list
 * query twice before returning zero; the second result is deliberately discarded. Completing a
 * full ring also repeats the original-host query and returns zero.
 */
int family2HostShouldMigrateToLocal_Metropolis(int host)
{
    int candidate;

    if (guberIsHostInSessionList_Metropolis(host))
        return 0;

    candidate = host + 1;
    for (;;) {
        if (candidate == host) {
            (void)guberIsHostInSessionList_Metropolis(candidate);
            return 0;
        }
        if (candidate >= 8)
            candidate = 0;
        if (candidate == g_family2LocalOwnerHost_Metropolis)
            return 1;
        if (guberIsHostInSessionList_Metropolis(candidate)) {
            (void)guberIsHostInSessionList_Metropolis(candidate);
            return 0;
        }
        ++candidate;
    }
}
