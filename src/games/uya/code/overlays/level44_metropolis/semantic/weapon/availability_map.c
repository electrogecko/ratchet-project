/* Weapon availability bitmask and its id<->bit maps (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_matchSetup;   /* *(void **)0x2417c0 */

#define SETUP_WEAPON_MASK 0x199   /* one byte, eight weapons */

/* weaponAvailabilityMapWeaponIdToBitIndex  30 instructions
 * contract : (int weaponId) -> int   (bit index, or -1)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE MAP IS NOT THE IDENTITY AND WEAPON 8 HAS NO BIT
 *
 * Ids 1..10 map to bits 1,2,0,3,4,5,7,-,6,8. Two swaps (1<->3 at the front, 7<->9 at the
 * back) and one hole. The hole is real: `sltiu 10` admits `weaponId - 1 == 7`, and that
 * table slot branches to the default, so weapon 8 returns -1 rather than falling off the
 * end.
 *
 * ## `weaponAvailabilityMapSetupWeaponIdToBitIndex` IS A VERBATIM DUPLICATE
 *
 * `0x53f9b8` is the same 30 instructions as `0x537738` with its own jump table at
 * `0x3ae420` instead of `0x3ae3c0`. Same cases, same values, same order. Two copies of one
 * function, so the source has two definitions -- almost certainly one per translation
 * unit, and they must both be emitted.
 */
int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId)
{
    int bit = -1;

    switch (weaponId) {
    case 1:  bit = 1; break;
    case 2:  bit = 2; break;
    case 3:  bit = 0; break;
    case 4:  bit = 3; break;
    case 5:  bit = 4; break;
    case 6:  bit = 5; break;
    case 7:  bit = 7; break;
    case 9:  bit = 6; break;
    case 10: bit = 8; break;
    }
    return bit;
}

/* weaponAvailabilityMapSetupWeaponIdToBitIndex  30 instructions
 * contract : (int weaponId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A second, identical copy of the map above at `0x53f9b8` with its own jump table. See the
 * note there.
 */
int weaponAvailabilityMapSetupWeaponIdToBitIndex_Metropolis(int weaponId)
{
    int bit = -1;

    switch (weaponId) {
    case 1:  bit = 1; break;
    case 2:  bit = 2; break;
    case 3:  bit = 0; break;
    case 4:  bit = 3; break;
    case 5:  bit = 4; break;
    case 6:  bit = 5; break;
    case 7:  bit = 7; break;
    case 9:  bit = 6; break;
    case 10: bit = 8; break;
    }
    return bit;
}

/* weaponAvailabilityMapBitIndexToWeaponId  29 instructions
 * contract : (int bitIndex) -> int   (weapon id, or -1)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The exact inverse of the forward map -- every one of the nine pairs round-trips. Written
 * as its own switch rather than a search, so the two tables must stay consistent by hand.
 *
 * Note the guard is `sltiu $4, 9` on the index directly, with no `-1` bias, where the
 * forward map biases by 1 first. Nine bits, ids 1..10 minus 8.
 */
int weaponAvailabilityMapBitIndexToWeaponId_Metropolis(int bitIndex)
{
    int id = -1;

    switch (bitIndex) {
    case 0: id = 3;  break;
    case 1: id = 1;  break;
    case 2: id = 2;  break;
    case 3: id = 4;  break;
    case 4: id = 5;  break;
    case 5: id = 6;  break;
    case 6: id = 9;  break;
    case 7: id = 7;  break;
    case 8: id = 10; break;
    }
    return id;
}

/* weaponAvailabilityIsWeaponEnabled  15 instructions
 * contract : (int weaponId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE DEFAULT IS "ENABLED", AND IT SHARES A REGISTER WITH THE BIT INDEX
 *
 * `$2 = 1` is materialised before the null check, so a missing match setup means every
 * weapon is enabled. The same `$2` then receives the return value of the map call and is
 * used as the shift amount. One register, two unrelated meanings, selected by a branch.
 *
 * ## A -1 index shifts by 31, not out of range
 *
 * `srav` masks the shift to five bits, so a weapon with no bit (id 8) reads bit 31 of a
 * byte-wide value -- always 0. The out-of-range case is handled by the instruction, not by
 * a test.
 */
int weaponAvailabilityIsWeaponEnabled_Metropolis(int weaponId)
{
    unsigned int mask;
    int bit;

    if (g_matchSetup == 0) {
        return 1;
    }
    mask = g_matchSetup[SETUP_WEAPON_MASK];
    bit = weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(weaponId);
    return ((int)mask >> (bit & 0x1F)) & 1;
}

/* weaponAvailabilityCountEnabled  14 instructions
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT COUNTS EIGHT BITS, NOT NINE, AND DOES NOT NULL-CHECK
 *
 * Two disagreements with its neighbour in the same file. The mask has nine meaningful bits
 * (indices 0..8) but the loop bound is `slti $4, 8`, so bit 8 -- weapon 10 -- is never
 * counted. And there is no `beqz` on the global, so a null match setup faults here where
 * `weaponAvailabilityIsWeaponEnabled` would have returned 1.
 *
 * Both are worth flagging as behaviour, not as reconstruction doubt: the assembly is
 * unambiguous on each.
 *
 * ## The byte is loaded once, before the loop
 *
 * `lbu $6, 409($2)` sits above the loop head; the accumulate `addu $5,$5,$2` is in the
 * branch's delay slot and so runs on every iteration including the last. A decompiler that
 * sinks the load into the body changes the emitted code.
 */
int weaponAvailabilityCountEnabled_Metropolis(void)
{
    unsigned int mask = g_matchSetup[SETUP_WEAPON_MASK];
    int count = 0;
    int i = 0;

    do {
        count += ((int)mask >> (i & 0x1F)) & 1;
        i++;
    } while (i < 8);

    return count;
}
