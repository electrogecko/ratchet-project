/* Seeded master selection (Task 13, semantic reconstruction -- not linked).
 *
 * How peers agree on which of them masters an object without exchanging a single
 * message: derive an index from the object's UID, and pick that many eligible
 * players in. Every peer runs the same arithmetic over the same player table and
 * lands on the same answer.
 *
 * The same design intent as guberMobyHandlePlayerLeft's forward-then-backward
 * scan, done a different way. Agreement by construction appears to be a standing
 * rule in this subsystem rather than a one-off.
 */
#include "proposed/guber.h"

extern void *g_playerSlots[8];       /* 0x2494a0 */
extern unsigned char g_seedTable[];  /* 0x3b6fe0, read at stride 255 */

/* The eligibility word.
 *
 * confidence: the *shape* is certain -- every instruction is accounted for. The
 *             *meaning* is not, and this is deliberately reconstructed as opaque
 *             arithmetic rather than given a plausible name.
 *
 * A byte at player +0x19e4 selects a row; when it is zero the whole computation is
 * skipped and the result is 0. Otherwise eight bytes are gathered from a table at
 * 0x3b6fe0 at stride 255, indexed by `(start + 5*i) & 7`. Five is coprime with
 * eight, so that visits all eight rows in a fixed permutation. The eight bytes are
 * then read back as two words, folded with the *address* of the marker byte, and
 * the second word is the result.
 *
 * Folding in an address makes the value depend on where the player structure sits
 * in memory, which is not something a checksum of player data would do. That,
 * plus a magic comparison value of 0x92 at the call site, reads more like an
 * obfuscated flag test than a hash. Recorded as observed; naming it "isBot" or
 * "isSpectator" would be inventing evidence.
 *
 * Note this makes the result depend on the pool address, so it is only stable
 * across peers if the player table sits at the same address on each -- which, for
 * a fixed-layout console title with no ASLR, it does.
 */
/* MOVED. This routine now lives in semantic/player/state_marker.c as
 * playerDecodeStateMarker_Metropolis, and is declared extern below.
 *
 * It was named "guber" here because the guber cluster is where it was first seen.
 * It is a player accessor: attachedMobyTargetIsEligible checks that a guber object
 * has family 0 before using these offsets, and vaGuberGetObjectByUID dispatches
 * family 0 to vaFindPlayerByHandle -- so family 0 objects are players, and +0x19e4
 * is a player field. A 0x54-byte GuberMobyObject could not hold it.
 *
 * ammoPickupCanBeCollectedByPlayer also decodes +0x19e4 and compares it against
 * 0x31, where guberMobyChooseSeededMaster compares the same byte against 0x92.
 * Same field, same decode, different constants -- so it is an enumerated state,
 * not the flag test this comment previously guessed at. */
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);

#if 0   /* superseded; kept for one release so the move is traceable */
int guberDecodeMarkerWord_Metropolis(unsigned char *marker)
{
    unsigned char code = *marker;
    unsigned char buf[8];
    unsigned int w0, w1;
    int start, i;

    if (code == 0) {
        return 0;
    }

    start = (int)(((unsigned int)marker - code) & 7);
    for (i = 0; i < 8; i++) {
        int row = (start + 5 * i) & 7;

        buf[i] = g_seedTable[code + 1 + row * 255];
    }

    w0 = ((unsigned int *)buf)[0] ^ (unsigned int)marker;
    w1 = ((unsigned int *)buf)[1] ^ w0;

    return (int)w1;
}
#endif

/* A player can master an object when the eligibility word is not 0x92, it has a
 * record at +0x2558, and that record's +0x04 is non-zero.
 *
 * Retail inlines this at both call sites, which is why the two loops below are
 * near-duplicates in the disassembly. */
static int guberPlayerIsEligibleMaster(void *player)
{
    void *rec;

    if (playerDecodeStateMarker_Metropolis((unsigned char *)player + 0x19E4) == 0x92) {
        return 0;
    }
    rec = *(void **)((char *)player + 0x2558);
    if (rec == 0) {
        return 0;
    }
    return *(int *)((char *)rec + 0x04) != 0;
}

/* guberMobyChooseSeededMaster  137 instructions
 * contract : (GuberObject *o) -> int, the chosen player's id
 * confidence: high on structure and on the seed arithmetic; the eligibility word
 *            is opaque (see above)
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * hazard   : with zero eligible players the modulo is a `divu` by zero. MIPS does
 *            not trap on it -- HI is left undefined -- and the second loop then
 *            finds no match, exits with the slot index at 8, and reads
 *            g_playerSlots[8], one past the end of an 8-entry array. Reproduced
 *            faithfully; a guard here would hide a real property of the original.
 * reach    : requires all eight player slots to be absent or ineligible.
 *            Eligibility depends on the opaque marker word, so this cannot be
 *            settled from the code alone. Unproven. Note the caller would have to
 *            be asking which player should master an object at a moment when no
 *            player can, which may be unreachable for reasons outside this
 *            function.
 *
 * The seed is (uid & 0xFFF) plus the top nibble, except when the top nibble is
 * 0xF, in which case only the low bits are used. Bits 24-27 are the family, so the
 * nibble folded in here is bits 28-31 -- above the family field, and 0xF is being
 * treated as a sentinel rather than as data.
 *
 * Two passes over the player table: count the eligible, then walk again and take
 * the (seed % count)-th. Two passes rather than collecting into an array, which
 * costs a second evaluation of the eligibility word per player but needs no
 * storage.
 */
int guberMobyChooseSeededMaster_Metropolis(GuberObject *o)
{
    unsigned int uid = o->uidWord;
    unsigned int seed = uid & 0xFFF;
    int eligible = 0;
    int index;
    int i;

    if ((uid & 0xF0000000) != 0xF0000000) {
        seed += uid >> 28;
    }

    for (i = 0; i < 8; i++) {
        if (g_playerSlots[i] != 0 && guberPlayerIsEligibleMaster(g_playerSlots[i])) {
            eligible++;
        }
    }

    index = (int)(seed % (unsigned int)eligible);   /* no guard in retail */

    {
        int seen = -1;

        for (i = 0; i < 8; i++) {
            if (g_playerSlots[i] != 0 && guberPlayerIsEligibleMaster(g_playerSlots[i])) {
                seen++;
                if (seen == index) {
                    break;
                }
            }
        }
        return *(int *)(*(char **)((char *)g_playerSlots[i] + 0x2558));
    }
}
