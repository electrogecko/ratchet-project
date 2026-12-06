/* Network-integrity secondary decoding and challenge-family selection.
 * Task 13 semantic reconstruction -- not linked.
 */

extern unsigned char D_257FC0[];
extern int D_2425B8;
extern int D_2425BC;
extern int D_2425C0;
extern int D_2425C8;
extern int D_2425CC;
extern int D_1A6C00;
extern int D_1A6C04;

extern int randomIntMod_Metropolis(int modulus);
extern unsigned int func_0x0019d650(void);
extern int networkIntegrityPickOccupiedSlotIndex_Metropolis(void);
extern unsigned char networkIntegrityQueuePrimaryChallenge_Metropolis(
    int challengeWord);
extern unsigned char networkIntegrityQueueSecondaryChallenge_Metropolis(
    int challengeWord);

/* networkIntegrityDecodeSecondaryChallengeRange  77 instructions
 * contract : decode one word to a start address and sixteen-bit segment selector
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : output pointers are unconditional; the even-word wrap loop assumes
 *            D_2425C8 < D_2425CC so its adjustment is negative
 *
 * Odd words carry a direct 22-bit start and an arithmetic high-field segment.
 * Even words use an 11-bit segment plus a signed fixed-point product:
 * `(multiplier * (word>>12) << 12) >> 32`, offset by D_2425C8 and repeatedly
 * wrapped by adding `D_2425C8-D_2425CC`.  Admission then rejects a full secondary
 * ring or a duplicate start/segment pair across all sixteen records.
 */
int networkIntegrityDecodeSecondaryChallengeRange_Metropolis(
    int challengeWord, int *outStart, unsigned short *outSegment)
{
    int start;
    unsigned short segment;
    int index;

    if ((challengeWord & 1) != 0) {
        start = (challengeWord >> 1) & 0x003FFFFF;
        segment = (unsigned short)((challengeWord >> 23) << 2);
    } else {
        long long product = (long long)D_2425C0 * (challengeWord >> 12);
        long long scaled = (long long)((unsigned long long)product << 12);

        segment = (unsigned short)((challengeWord >> 1) & 0x07FF);
        start = (int)(scaled >> 32) + D_2425C8;
        while (start >= D_2425CC) {
            start += D_2425C8 - D_2425CC;
        }
    }

    if (((D_2425BC + 1) & 0x0F) == D_2425B8) {
        return 0;
    }

    for (index = 0; index < 16; ++index) {
        unsigned char *record = D_257FC0 + index * 0x10;

        if (*(int *)(record + 0x00) == start &&
            *(short *)(record + 0x04) == (short)segment) {
            return 0;
        }
    }

    *outStart = start;
    *outSegment = segment;
    return 1;
}

/* networkIntegrityPickChallenge  103 instructions
 * contract : choose, queue, and return one challenge token plus family mode
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a zero total weight reaches randomIntMod(0); strict bucket boundary
 *            comparisons create one-value inclusions beyond nominal weights
 *
 * Bit zero enables a 75-unit direct-primary bucket, bit one enables a separate
 * 75-unit occupied-table bucket, and D_1A6C04 enables a 25-unit direct-secondary
 * bucket.  Each direct path makes up to 22 attempts.  The occupied path first
 * queues its picked word as secondary, but all 21 retries queue newly picked
 * occupied words as primary—a retail asymmetry preserved exactly.
 */
unsigned char networkIntegrityPickChallenge_Metropolis(
    int *outChallengeWord, unsigned char *outMode)
{
    int primaryWeight = (D_1A6C00 & 1) != 0 ? 75 : 0;
    int occupiedWeight = (D_1A6C00 & 2) != 0 ? 75 : 0;
    int secondaryWeight = D_1A6C04 != 0 ? 25 : 0;
    int selection;
    int attempt;
    unsigned char token;

    *outChallengeWord = -1;
    *outMode = 0;
    selection = randomIntMod_Metropolis(
        primaryWeight + occupiedWeight + secondaryWeight);

    if (selection <= primaryWeight) {
        for (attempt = 0; attempt < 22; ++attempt) {
            int challengeWord = (int)(func_0x0019d650() & 0xFFFFFFFEu);

            *outChallengeWord = challengeWord;
            token = networkIntegrityQueuePrimaryChallenge_Metropolis(
                challengeWord);
            if (token != 0) {
                return token;
            }
        }
        return 0;
    }

    selection -= primaryWeight;
    if (selection <= secondaryWeight) {
        *outMode = 1;
        for (attempt = 0; attempt < 22; ++attempt) {
            int challengeWord = (int)(func_0x0019d650() & 0xFFFFFFFEu);

            *outChallengeWord = challengeWord;
            token = networkIntegrityQueueSecondaryChallenge_Metropolis(
                challengeWord);
            if (token != 0) {
                return token;
            }
        }
        return 0;
    }

    *outMode = 1;
    *outChallengeWord = networkIntegrityPickOccupiedSlotIndex_Metropolis();
    token = networkIntegrityQueueSecondaryChallenge_Metropolis(
        *outChallengeWord);
    if (token != 0) {
        return token;
    }

    for (attempt = 0; attempt < 21; ++attempt) {
        *outChallengeWord = networkIntegrityPickOccupiedSlotIndex_Metropolis();
        token = networkIntegrityQueuePrimaryChallenge_Metropolis(
            *outChallengeWord);
        if (token != 0) {
            return token;
        }
    }
    return 0;
}
