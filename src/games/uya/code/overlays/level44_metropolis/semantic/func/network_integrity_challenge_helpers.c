/* Network-integrity challenge slot and event helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_257D40[];                         /* 0x257d40 */
extern unsigned char D_257E80[];                         /* 0x257e80 */
extern unsigned char D_257FC0[];                         /* 0x257fc0 */
extern int D_1A6C0C[];                                  /* 0x1a6c0c */
extern int D_1A5FC0;                                    /* 0x1a5fc0 */
extern int D_1A6C00;                                    /* 0x1a6c00 */
extern unsigned short D_2425A4;                         /* 0x2425a4 */
extern int D_2425A8;                                    /* 0x2425a8 */
extern int D_2425B4;                                    /* 0x2425b4 */
extern int D_2425BC;                                    /* 0x2425bc */

extern int networkIntegrityDecodeSecondaryChallengeRange_Metropolis(
    int challengeWord, void *rangeStart, void *rangeEnd);
extern int randomIntMod_Metropolis(int modulus);
extern void *guberEventCreateForMoby_Metropolis(
    void *moby, int type, int arg2, int arg3);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int size);
extern void guberMobyEnsureStatic_Metropolis(void *moby);
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previousState);
extern void vaMobyDeleteFunc_Metropolis(void *moby);

/* networkIntegrityValidatePrimaryChallengeSlot_Metropolis  38 instructions
 * contract : validate one primary token and copy its result word to the slot
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : token indices select one of two unchecked 0x14-byte tables; keys
 *            above 0xffff cannot equal the stored zero-extended halfword
 *
 * ## TABLE ZERO CAN SWITCH ITS COMPARISON FROM +0XC TO +0X8
 */
int networkIntegrityValidatePrimaryChallengeSlot_Metropolis(
    int challengeKey, void *slotRecord)
{
    int index = challengeKey & 0x3F;
    unsigned char *challenge;
    int expected;

    if (index < 0x10) {
        challenge = D_257D40 + index * 0x14;
        if ((int)*(unsigned short *)(challenge + 2) != challengeKey)
            return 0;
        expected = *(int *)(challenge + (challenge[1] != 0 ? 8 : 0x0C));
    } else {
        challenge = D_257E80 + (index - 0x10) * 0x14;
        if ((int)*(unsigned short *)(challenge + 2) != challengeKey)
            return 0;
        expected = *(int *)(challenge + 0x0C);
    }

    if (*(int *)(challenge + 4) != expected)
        return 0;
    *(int *)slotRecord = *(int *)(challenge + 0x10);
    return 1;
}

/* networkIntegrityValidateSecondaryChallengeSlot_Metropolis  18 instructions
 * contract : validate an exact secondary token in state -1 and copy its result
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the unusual 0x2f mask is exact and can address beyond the sixteen
 *            records used by the queue cursor
 *
 * ## SECONDARY VALIDATION INDEXES WITH 0X2F, NOT 0X3F
 */
int networkIntegrityValidateSecondaryChallengeSlot_Metropolis(
    int challengeWord, void *slotRecord)
{
    unsigned char *challenge =
        D_257FC0 + (challengeWord & 0x2F) * 0x10;

    if (*(int *)(challenge + 8) != challengeWord ||
        *(short *)(challenge + 6) != -1)
        return 0;
    *(int *)slotRecord = *(int *)(challenge + 0x0C);
    return 1;
}

/* networkIntegrityValidateSlotChallenge_Metropolis  24 instructions
 * contract : validate a pending slot through its selected challenge family
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : success clears +4; failure deliberately returns whether +4 was
 *            already zero rather than returning the validator result directly
 *
 * ## A ZERO PENDING TOKEN IS ALREADY VALID
 */
int networkIntegrityValidateSlotChallenge_Metropolis(void *slotPointer)
{
    unsigned char *slot = (unsigned char *)slotPointer;
    int valid;

    if (*(int *)(slot + 4) == 0)
        return 1;

    if (slot[0x0A] == 0)
        valid = networkIntegrityValidatePrimaryChallengeSlot_Metropolis(
            *(short *)(slot + 8), slot);
    else
        valid = networkIntegrityValidateSecondaryChallengeSlot_Metropolis(
            *(short *)(slot + 8), slot);
    if (valid != 0)
        *(int *)(slot + 4) = 0;
    return *(int *)(slot + 4) == 0;
}

/* networkIntegrityQueueChallengeResultEvent_Metropolis  21 instructions
 * contract : queue type-one event carrying a four-byte challenge result
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event allocation is trusted; the route field keeps only eight bits
 *
 * ## THE SLOT INDEX IS STORED IN THE EVENT'S +0X50 ROUTE WORD
 */
void networkIntegrityQueueChallengeResultEvent_Metropolis(
    Moby *moby, int slotIndex, int challengeWord)
{
    void *event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0);

    *(int *)((unsigned char *)event + 0x50) = slotIndex & 0xFF;
    guberEventWriteBytes_Metropolis(event, &challengeWord, 4);
}

/* networkIntegrityPickOccupiedSlotIndex_Metropolis  24 instructions
 * contract : return the selected nonzero entry from a 192-word occupancy table
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the random ordinal is decremented before its zero test; an input
 *            ordinal of zero therefore scans to the fallback return zero
 *
 * ## ZERO TABLE WORDS DO NOT CONSUME THE RANDOM ORDINAL
 */
int networkIntegrityPickOccupiedSlotIndex_Metropolis(void)
{
    int ordinal = randomIntMod_Metropolis(D_2425B4);
    int index;

    for (index = 0; index < 0xC0; ++index) {
        int value = D_1A6C0C[index];

        if (value != 0) {
            --ordinal;
            if (ordinal == 0)
                return value;
        }
    }
    return 0;
}

/* networkIntegrityQueueSecondaryChallenge_Metropolis  37 instructions
 * contract : decode into the ring slot, stamp its token/state, and advance it
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the return is the token's low byte, not a normalized success flag;
 *            the base id and shifted counter are ORed without masking
 *
 * ## SUCCESS CAN STILL RETURN ZERO WHEN THE PACKED TOKEN'S LOW BYTE IS ZERO
 */
unsigned char networkIntegrityQueueSecondaryChallenge_Metropolis(
    int challengeWord)
{
    unsigned char *challenge = D_257FC0 + D_2425BC * 0x10;
    unsigned short packed;
    int token;

    if (!networkIntegrityDecodeSecondaryChallengeRange_Metropolis(
            challengeWord, challenge, challenge + 4))
        return 0;

    packed = (unsigned short)(D_2425A4 |
        ((unsigned short)D_2425A8 << 6));
    token = (short)packed;
    *(short *)(challenge + 6) = 1;
    *(int *)(challenge + 8) = token;
    ++D_2425A8;
    D_2425BC = (D_2425BC + 1) & 0x0F;
    return (unsigned char)token;
}

/* networkIntegrityUpdate_Metropolis  37 instructions
 * contract : initialize state-zero integrity mobies when enabled, else delete
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar +0x1c/+0x1e are signed halfwords; the ensure-static call sees
 *            incidental live a1=-1/a2=1 registers that its one-argument ABI ignores
 *
 * ## INITIALIZATION REQUIRES BOTH THE GLOBAL DISABLE TO BE ZERO AND ENABLE NONZERO
 */
void networkIntegrityUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (moby->state != 0)
        return;

    if (D_1A5FC0 == 0 && D_1A6C00 != 0) {
        guberMobyEnsureStatic_Metropolis(moby);
        moby->updateDist = 0x10;
        *(short *)(pvars + 0x1E) = 0x00A0;
        *(short *)(pvars + 0x1C) = -3;
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    } else {
        vaMobyDeleteFunc_Metropolis(moby);
    }
}
