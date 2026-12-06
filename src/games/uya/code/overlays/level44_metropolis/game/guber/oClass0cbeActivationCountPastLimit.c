/* oClass 0xcbe (linked control moby) state predicates.
 *
 * Both are called with a Moby taken from an array of 256-byte records
 * (base + index << 8) and both return an int the caller keeps, so each is
 * int f(Moby *). The guarded field lives on the linked pVar block: the
 * activation count at +0xb8 and the pad-in-use flag at +0x40.
 *
 * Both read oClass through the struct member. That was not always possible: the
 * first function originally needed an explicit cast, because at the time this was
 * integrated the shared profile lacked -fno-reorder-blocks and rephrasing changed
 * the branch shape and the sizes (40/56 -> 44/64). With that flag now in the
 * profile the member form compiles identically, so the asymmetry is gone.
 *
 * Worth remembering generally: a "this phrasing is load bearing" constraint can
 * be an artefact of the compiler profile at the time, and is worth re-testing
 * after the profile changes rather than treated as permanent.
 */

#include "uya_overlay_types.h"

int oClass0cbeActivationCountPastLimit_Metropolis(Moby *moby) {
    short oClass = moby->oClass;
    int res = 0;
    if (oClass == 3262) {
        int *pVar = (int *)moby->pVar;
        res = (pVar[46] < 3) ^ 1;
    }
    return res;
}

int oClass0cbeLinkedPadCanUse_Metropolis(Moby *moby) {
    int bVar1 = 1;
    if (moby->oClass == 0xcbe) {
        if (*(int *)((char *)moby->pVar + 0x40) == 0) {
            if (2 < *(int *)((char *)moby->pVar + 0xb8)) {
                bVar1 = 0;
            }
        } else {
            bVar1 = 0;
        }
    }
    return bVar1;
}

/* Also reached with a Moby from the same array, returning a value the caller
 * keeps. Phrased over char* rather than Moby* because that is the form the
 * verified manifest records; retyping it risks moving the generated code.
 * g_34f4ec is defined in level44_metropolis_externs.ld -- the array size is
 * load bearing, since it decides absolute vs $gp-relative addressing.
 */
extern char g_34f4ec[100];

int oClass0cbeGetSlotTeamValue_Metropolis(char *p) {
    char *sub = *(char**)(p + 104);
    int idx = *(int*)(sub + 28);
    int base = *(int*)g_34f4ec;
    int addr = base + (idx << 2);
    return *(int*)(addr + 136);
}
