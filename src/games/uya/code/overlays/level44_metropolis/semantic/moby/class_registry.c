/* Moby class registration and damage-source resolution (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyBindFunctionMapForOClass_Metropolis(int oClass, int which);
extern void mobyRelocateClassRecord_Metropolis(void *record, void *a, void *b, int oClass);

extern unsigned char g_mobyOClassIndexMap[];   /* 0x26e850 */
extern short g_mobyRegisteredOClasses[];       /* 0x26e670 */
extern void *g_mobyClassRecords[];             /* 0x26de00 */
extern unsigned int g_mobyClassFlagWords[];    /* 0x2712f0 */
extern int g_mobyClassCountB;                  /* 0x2485c0 */
extern int g_mobyClassCountA;                  /* 0x2485c4 */
extern int g_mobyClassCountAPublished;         /* %gp_rel 0x1dcd34 -- see below */

/* mobyRegisterClassRecord  44 instructions
 * contract : (void *record, void *a, void *b, int oClass) -> void
 * confidence: high on the instructions
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : **the null-record path increments a DIFFERENT global from the one it
 *            reads.** It loads 0x2485c4, adds 1, and stores to %gp_rel 0x1dcd34.
 *            The populated path, by contrast, reads and writes 0x2485c0 correctly.
 *
 *            This was initially suspected to be a splat symbolisation artifact,
 *            because mobyRefreshReusableDynamicSlotCount has the same shape. It is
 *            not. Decoding the raw word 0xAF820484 gives `sw $v0, 0x484($gp)`, and
 *            gp (0x1dc8b0) + 0x484 is exactly 0x1dcd34 -- splat is right, and the
 *            two addresses are genuinely distinct.
 *
 *            So 0x2485c4 never advances, and every registration through this path
 *            binds function-map slot 0. Two independent functions now show the same
 *            read-one-write-another shape, which makes it a convention rather than
 *            a typo -- but what the convention is remains unknown. Reproduced
 *            exactly; not filed as a hazard for the same reason as its sibling.
 *
 * The populated path builds four parallel entries indexed by the running count:
 * an oClass-to-index byte, an index-to-oClass halfword, the record pointer, and a
 * flag word derived from `record[+0x2d] << 10` -- overridden to 0x100000 when that
 * byte is 0xFF, the same "none" sentinel the animation fields use.
 */
void mobyRegisterClassRecord_Metropolis(void *record, void *a, void *b, int oClass)
{
    if (record == 0) {
        mobyBindFunctionMapForOClass_Metropolis(oClass, 1);
        g_mobyOClassIndexMap[oClass] = (unsigned char)g_mobyClassCountA;
        g_mobyClassCountAPublished = g_mobyClassCountA + 1;   /* see risks */
        return;
    }

    {
        int n = g_mobyClassCountB;
        unsigned char tag = *((unsigned char *)record + 0x2D);

        g_mobyOClassIndexMap[oClass] = (unsigned char)n;
        g_mobyRegisteredOClasses[n] = (short)oClass;
        g_mobyClassRecords[n] = record;
        g_mobyClassFlagWords[n] = (unsigned int)tag << 10;
        if (tag == 0xFF) {
            g_mobyClassFlagWords[n] = 0x100000;
        }

        mobyRelocateClassRecord_Metropolis(record, a, b, oClass);
        mobyBindFunctionMapForOClass_Metropolis(oClass, 0);
        g_mobyClassCountB = n + 1;
    }
}

extern void *g_playerSlots[8];        /* 0x2494a0 */
extern short g_mobyDamageKindTable[]; /* 0x3ba090, 0x80-byte stride */

#define PLAYER_OWNED_MOBY 0x450

/* mobyResolveDamageSourceKind  55 instructions
 * contract : (Moby *m) -> int, a damage-source kind, or 0xFF when unclassified
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three resolution strategies tried in order, cheapest first.
 *
 * **A jump table over an oClass range.** `oClass - 0x1087` is sign-extended and
 * tested against 0x1e unsigned, so exactly the classes 0x1087..0x10a4 dispatch
 * through `jtbl_0039D0C0_text`. Most entries return a small constant; two are
 * shared exits reached from the fallbacks below. The unsigned compare after a
 * signed subtract is what makes a class below 0x1087 fall through rather than
 * indexing backwards.
 *
 * **Player ownership.** Scans the eight player slots for one whose owned moby
 * (+0x450) is this moby, or whose owned moby matches this moby's parent-ish pointer
 * at +0xb8. A hit returns the player's +0x478.
 *
 * **A class table.** Walks 16 entries of 0x80 bytes at 0x3ba090 comparing oClass,
 * again also trying +0xb8. A hit returns the loop index.
 *
 * Both fallbacks consult +0xb8 as a second chance, so a moby inherits its damage
 * kind from that pointer when its own class is unlisted. That is the same
 * two-chances structure in both loops, written out twice rather than shared.
 */
int mobyResolveDamageSourceKind_Metropolis(Moby *m)
{
    int slot;
    int i;

    /* range-dispatched classes are reproduced by their table; the jump table
     * itself is data and is not restated here */
    if ((unsigned int)(m->oClass - 0x1087) < 0x1E) {
        extern int mobyDamageKindJumpTable_Metropolis(Moby *m);
        return mobyDamageKindJumpTable_Metropolis(m);
    }

    for (slot = 0; slot < 8; slot++) {
        unsigned char *player = (unsigned char *)g_playerSlots[slot];
        void *owned;

        if (player == 0) {
            continue;
        }
        owned = *(void **)(player + PLAYER_OWNED_MOBY);
        if (owned == (void *)m) {
            return *(int *)(player + 0x478);
        }
        if (*(void **)((char *)m + 0xB8) != 0
            && *(void **)((char *)m + 0xB8) == owned) {
            return *(int *)(player + 0x478);
        }
    }

    for (i = 0; i < 16; i++) {
        short want = g_mobyDamageKindTable[(i * 0x80 + 4) / 2];
        Moby *parent = *(Moby **)((char *)m + 0xB8);

        if (m->oClass == want) {
            return i;
        }
        if (parent != 0 && parent->oClass == want) {
            return i;
        }
    }
    return 0xFF;
}

extern Moby *g_mobyAnimBlendOwner[16];      /* 0x248540 */
extern int g_mobyAnimBlendAge[16];          /* 0x248580 */
extern void mobyAnimTickMain_Metropolis(Moby *m);

/* mobyAnimBlendRegistryTick  46 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ages the 16 blend-registry slots each frame, evicting entries whose owner has
 * gone stale and forcing an animation tick on those that have waited long enough.
 *
 * ## Four ways a slot is released, and they are not interchangeable
 *
 *   - owner pointer null            -> clear the age only, leave the slot
 *   - owner's +0x20 bit 7 set       -> clear BOTH owner and age
 *   - owner's sequence is not 0xFF  -> clear BOTH
 *   - sequence record's +0x13 does
 *     not match the current sequence -> leave both, skip the tick
 *
 * The first case clears only the age because the slot is already empty; the
 * distinction matters because `mobyAnimBlendRegistryAcquireSlot` treats a null
 * owner as available regardless of age.
 *
 * ## The age gate is 20 frames
 *
 * A slot ticks only once its age reaches 0x14. Below that the age is incremented
 * and nothing else happens, so a newly acquired slot is left alone for twenty
 * frames before the registry forces work on it.
 *
 * When it does tick, it first writes `1.0 - moby[+0x4c]` into the blend fraction at
 * +0x44 -- so the cached first-frame time from mobyAnimSetSequenceImmediate becomes
 * the *complement* of the blend. That inversion is the only place the two fields
 * are related, and it is easy to drop.
 */
void mobyAnimBlendRegistryTick_Metropolis(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        Moby *owner = g_mobyAnimBlendOwner[i];
        unsigned char *p;
        unsigned char *rec;

        if (owner == 0) {
            g_mobyAnimBlendAge[i] = 0;
            continue;
        }

        p = (unsigned char *)owner;
        if (p[0x20] & 0x80) {
            g_mobyAnimBlendOwner[i] = 0;
            g_mobyAnimBlendAge[i] = 0;
            continue;
        }
        if (p[0x42] != 0xFF) {
            g_mobyAnimBlendOwner[i] = 0;
            g_mobyAnimBlendAge[i] = 0;
            continue;
        }

        if (p[0x31] != 0 || g_mobyAnimBlendAge[i] < 0x14) {
            g_mobyAnimBlendAge[i]++;
            continue;
        }

        rec = *(unsigned char **)((char *)owner->pClass
                                  + (unsigned int)p[0x43] * 4 + 0x48);
        if (rec[0x13] != p[0x42]) {
            continue;
        }

        *(float *)(p + 0x44) = 1.0f - *(float *)(p + 0x4C);
        mobyAnimTickMain_Metropolis(g_mobyAnimBlendOwner[i]);
    }
}
