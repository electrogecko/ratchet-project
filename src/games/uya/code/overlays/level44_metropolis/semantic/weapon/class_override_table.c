/* Checksum-gated weapon-stat override table (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_weaponTable[];              /* 0x3ba090, 128-byte rows, 25 rows */
extern unsigned int g_crc32Table[];                /* 0x3a04a8 */
extern unsigned char weaponClassOverrideTable_Metropolis[];        /* 0x1a6f10, 468 bytes */
extern unsigned int weaponClassOverrideTableChecksumExpected_Metropolis;

#define OVERRIDE_TABLE_BYTES 468
#define WEAPON_ROW_STRIDE    128
#define WEAPON_ROW_COUNT     25

#define ROW_CLASS_ID   0x04   /* signed short -- the bias every override is stored against */
#define ROW_SHORT_STAT 0x1E
#define ROW_FLOAT_A    0x24
#define ROW_FLOAT_B    0x28
#define ROW_FLOAT_C    0x30
#define ROW_FLOAT_D    0x34

/* Per-weapon override arrays, all indexed by the same 0..24 counter. */
#define OVR_SHORT   ((short *)0x1A6F10)
#define OVR_FLOAT_A ((float *)0x1A6F44)
#define OVR_FLOAT_B ((float *)0x1A6FA8)
#define OVR_FLOAT_C ((float *)0x1A700C)
#define OVR_FLOAT_D ((float *)0x1A7070)

/* Five whole-game overrides, biased by a literal oclass rather than a row's class id. */
#define OVR_GLOBAL_0 (*(float *)0x1A70D4)
#define OVR_GLOBAL_1 (*(float *)0x1A70D8)
#define OVR_GLOBAL_2 (*(float *)0x1A70DC)
#define OVR_GLOBAL_3 (*(float *)0x1A70E0)
#define OVR_GLOBAL_4 (*(float *)0x1A70E4)

/* weaponClassOverrideApplyShortDelta  28 instructions
 * contract : (int weaponIndex, short *field, short overrideValue) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE OVERRIDE TABLE IS STORED BIASED BY EACH WEAPON'S OWN CLASS ID
 *
 * The value actually applied is `overrideValue - row[+4]`, where `+4` is the row's class id
 * -- the same field `playerUpdateWeaponSlotInputAndMobyState` reads to pick a switch class.
 * So the table on disk never contains a plain stat value; every entry is pre-added to a
 * number that depends on which weapon it belongs to. Reading the table without the bias
 * gives nonsense, which is presumably the point.
 *
 * ## DECREASES ARE FREE, INCREASES ARE CLAMPED
 *
 * Both this and the float appliers share one rule:
 *
 *     if (delta <= 0)          do nothing
 *     else if (delta < current) apply             -- lowering a stat is always allowed
 *     else if (|current - delta| < tolerance) apply
 *
 * so the table can weaken a weapon by any amount but can only strengthen it a little. That
 * is a tamper limiter, not a design knob.
 *
 * ## The tolerance here has no floor, unlike the float versions
 *
 * `current / 2`, computed with the signed-divide idiom `(x + ((unsigned short)x >> 15)) >> 1`.
 * The float appliers clamp the same ratio up to 5.0 or 6.0; this one does not, so a small
 * short stat can only ever be nudged by one.
 */
void weaponClassOverrideApplyShortDelta_Metropolis(int weaponIndex, short *field,
                                                   short overrideValue)
{
    int current = *field;
    int bias = *(short *)(&g_weaponTable[weaponIndex * WEAPON_ROW_STRIDE]
                          + ROW_CLASS_ID);
    int delta = (short)(overrideValue - bias);
    int gap = current - delta;

    if (gap < 1) {
        gap = -gap;
    }
    if (delta > 0) {
        if (delta < current) {
            *field = (short)(overrideValue - bias);
        } else if (gap < ((current + (*(unsigned short *)field >> 15)) >> 1)) {
            *field = (short)(overrideValue - bias);
        }
    }
}

/* weaponClassOverrideApplyFloatDelta  37 instructions
 * contract : (float overrideValue, int weaponIndex, float *field) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The float form of the rule above, with the tolerance clamped up to 5.0.
 *
 * ## The bias is an integer field converted to float on every call
 *
 * `lh` then `cvt.s.w` -- the class id is a short and is widened per call rather than being
 * cached. Four of these run per weapon per pass, so 100 conversions of 25 distinct values.
 *
 * ## `abs.s` is computed unconditionally, before the zero test
 *
 * `$f1 = |current - delta|` is materialised at 0x537c90, four instructions before the
 * `c.lt.s $f0, $f12` that decides whether anything happens at all. On the common
 * "no override" path it is dead work that must still be emitted.
 */
void weaponClassOverrideApplyFloatDelta_Metropolis(float overrideValue, int weaponIndex,
                                                   float *field)
{
    float current = *field;
    float bias = (float)*(short *)(&g_weaponTable[weaponIndex * WEAPON_ROW_STRIDE]
                                   + ROW_CLASS_ID);
    float delta = overrideValue - bias;
    float gap = current - delta;
    float tolerance = 5.0f;

    if (gap < 0.0f) {
        gap = -gap;
    }
    if (current * 0.5f > 5.0f) {
        tolerance = current * 0.5f;
    }
    if (delta > 0.0f) {
        if (delta < current) {
            *field = delta;
        } else if (gap < tolerance) {
            *field = delta;
        }
    }
}

/* weaponClassOverrideApplyGlobalFloatDelta  32 instructions
 * contract : (float overrideValue, float *field, int baseOClass) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Identical to the per-weapon float applier except that the bias is passed in as a literal
 * oclass instead of being read from a table row, and the tolerance floor is **6.0 rather
 * than 5.0**. One digit apart in two functions that are otherwise the same shape -- worth
 * not unifying.
 */
void weaponClassOverrideApplyGlobalFloatDelta_Metropolis(float overrideValue, float *field,
                                                         int baseOClass)
{
    float current = *field;
    float delta = overrideValue - (float)baseOClass;
    float gap = current - delta;
    float tolerance = 6.0f;

    if (gap < 0.0f) {
        gap = -gap;
    }
    if (current * 0.5f > 6.0f) {
        tolerance = current * 0.5f;
    }
    if (delta > 0.0f) {
        if (delta < current) {
            *field = delta;
        } else if (gap < tolerance) {
            *field = delta;
        }
    }
}

/* weaponClassOverrideTableChecksum  63 instructions
 * contract : (void) -> unsigned int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A standard table-driven CRC32 over `[0x1a6f10, 0x1a70e4)` -- 468 bytes, 117 words --
 * using the table at `0x3a04a8`, unrolled four bytes per iteration.
 *
 * ## THE ALIGNMENT PREAMBLE IS DEAD AT RUNTIME AND STILL EMITTED
 *
 *     $4 = -1
 *     slt  $3, $4, $5        -- $5 is an address, so always 1
 *     addiu $2, $5, 15       -- computed
 *     movn  $2, $5, $3       -- and immediately discarded
 *     $3 = $5 - (($5 >> 4) << 4)   -- $5 & 15, and 0x1a6f10 is 16-byte aligned
 *     beqz $3, ...           -- so the remainder loop is always skipped
 *
 * Six instructions that constant-fold to "take the branch". The compiler emitted a generic
 * unroll preamble for a base address it could not prove aligned; it is aligned. All six
 * must be reproduced.
 *
 * ## The seed is spilled to the stack and reloaded to return
 *
 * `sw $4, 0($29)` at entry and `lw $2, 0($29)` at exit, with the running value kept in `$4`
 * throughout. The stack slot is written once with the initial `0xffffffff` and read once
 * after the loop has already stored the final value over it.
 */
unsigned int weaponClassOverrideTableChecksum_Metropolis(void)
{
    unsigned int *p = (unsigned int *)weaponClassOverrideTable_Metropolis;
    unsigned int *end = (unsigned int *)(weaponClassOverrideTable_Metropolis
                                         + OVERRIDE_TABLE_BYTES);
    unsigned int crc = 0xFFFFFFFF;

    do {
        unsigned int word = *p++;

        crc = ((crc ^ word) >> 8) ^ g_crc32Table[(crc ^ word) & 0xFF];
        crc = (crc >> 8) ^ g_crc32Table[crc & 0xFF];
        crc = (crc >> 8) ^ g_crc32Table[crc & 0xFF];
        crc = (crc >> 8) ^ g_crc32Table[crc & 0xFF];
    } while (p < end);

    return crc;
}

/* weaponClassApplyOverrideTableIfValid  147 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the five global overrides are matched to their target addresses from the call
 *            sites; the addresses are exact but what each one tunes is not established here
 *
 * The whole mechanism: checksum the override table, and if it matches the stored expected
 * value, fold every entry into the live weapon class table.
 *
 * ## THIS IS AN ANTI-TAMPER PATH, NOT A CONFIGURATION PATH
 *
 * A CRC gate, values biased per weapon so the table is unreadable in isolation, and appliers
 * that let a stat be lowered freely but raised only within half its current value. Three
 * independent measures around 468 bytes of data. A failed checksum is silent -- the function
 * simply returns and the stock stats stand.
 *
 * ## THE LAST GLOBAL OVERRIDE SITS EXACTLY AT THE END OF THE CHECKSUMMED RANGE
 *
 * The checksum covers `[0x1a6f10, 0x1a70e4)`. The five globals are at `0x1a70d4`, `d8`,
 * `dc`, `e0` and `e4` -- so the fifth is the first word *past* the range and is not
 * protected by the CRC. It is still clamped by the applier, so the gap is not unbounded,
 * but it is a gap.
 *
 * ## Five parallel arrays walked by one counter, four pointers bumped by 128 each
 *
 * The loop advances five source pointers and five destination pointers per iteration for 25
 * weapons. The short array is indexed by pointer increment; the four float arrays are
 * indexed twice over -- once by an incremented pointer (`0x1a6f44`) and three times by
 * `index * 4` added to a literal base. Two addressing styles for four identical arrays.
 *
 * ## A zero comparand is materialised once and used for three of five tests
 *
 * `fVar5 = 0.0` is set after the loop and used for globals 1, 2 and 3, while globals 0 and 4
 * compare against a fresh literal `0.0`. Same value, two sources, in five consecutive `if`s.
 */
void weaponClassApplyOverrideTableIfValid_Metropolis(void)
{
    unsigned char *row;
    short *shortSrc;
    float *floatSrcA;
    int i;

    if (weaponClassOverrideTableChecksum_Metropolis()
        != weaponClassOverrideTableChecksumExpected_Metropolis) {
        return;
    }

    row = &g_weaponTable[0];
    shortSrc = OVR_SHORT;
    floatSrcA = OVR_FLOAT_A;

    for (i = 0; i < WEAPON_ROW_COUNT; i++) {
        if (*shortSrc > 0) {
            weaponClassOverrideApplyShortDelta_Metropolis(
                i, (short *)(row + ROW_SHORT_STAT), *shortSrc);
        }
        if (*floatSrcA > 0.0f) {
            weaponClassOverrideApplyFloatDelta_Metropolis(
                *floatSrcA, i, (float *)(row + ROW_FLOAT_A));
        }
        if (OVR_FLOAT_B[i] > 0.0f) {
            weaponClassOverrideApplyFloatDelta_Metropolis(
                OVR_FLOAT_B[i], i, (float *)(row + ROW_FLOAT_B));
        }
        if (OVR_FLOAT_C[i] > 0.0f) {
            weaponClassOverrideApplyFloatDelta_Metropolis(
                OVR_FLOAT_C[i], i, (float *)(row + ROW_FLOAT_C));
        }
        if (OVR_FLOAT_D[i] > 0.0f) {
            weaponClassOverrideApplyFloatDelta_Metropolis(
                OVR_FLOAT_D[i], i, (float *)(row + ROW_FLOAT_D));
        }
        row += WEAPON_ROW_STRIDE;
        shortSrc++;
        floatSrcA++;
    }

    if (OVR_GLOBAL_0 > 0.0f) {
        weaponClassOverrideApplyGlobalFloatDelta_Metropolis(
            OVR_GLOBAL_0, (float *)0x246CA4, 0x107C);
    }
    if (OVR_GLOBAL_1 > 0.0f) {
        weaponClassOverrideApplyGlobalFloatDelta_Metropolis(
            OVR_GLOBAL_1, (float *)0x246CAC, 0x107C);
    }
    if (OVR_GLOBAL_2 > 0.0f) {
        weaponClassOverrideApplyGlobalFloatDelta_Metropolis(
            OVR_GLOBAL_2, (float *)0x247158, 0x107E);
    }
    if (OVR_GLOBAL_3 > 0.0f) {
        weaponClassOverrideApplyGlobalFloatDelta_Metropolis(
            OVR_GLOBAL_3, (float *)0x246E64, 0x107E);
    }
    if (OVR_GLOBAL_4 > 0.0f) {
        weaponClassOverrideApplyGlobalFloatDelta_Metropolis(
            OVR_GLOBAL_4, (float *)0x246BB0, 0x10C2);
    }
}
