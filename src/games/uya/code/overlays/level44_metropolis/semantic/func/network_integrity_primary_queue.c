/* Network-integrity primary challenge admission and queueing.
 * Task 13 semantic reconstruction -- not linked.
 */

extern unsigned char D_257D40[]; /* sixteen 0x14-byte primary records */
extern int D_2425A0;             /* primary read cursor */
extern int D_2425A4;             /* primary write cursor */
extern int D_2425A8;             /* token generation counter */

extern int networkIntegrityDecodePrimaryChallengeRange_Metropolis(
    int challengeWord, void *outStart, void *outEnd, void *outSegment);

/* networkIntegrityCanQueuePrimaryChallenge  55 instructions
 * contract : challenge plus four optional-output lanes -> admission boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : only outStart is null-tested; when nonnull, the other three output
 *            pointers are trusted.  All sixteen records participate in duplicate
 *            detection regardless of ring occupancy.
 *
 * Rejects a full ring or a start/end pair already present in any primary record.
 * Decoder failure is deliberately not rejection: its boolean is returned through
 * outMode while admission itself remains true.  This lets the queue choose start
 * versus end as its expected word according to how decoding classified the range.
 */
int networkIntegrityCanQueuePrimaryChallenge_Metropolis(
    int challengeWord, int *outStart, int *outEnd,
    unsigned short *outSegment, unsigned char *outMode)
{
    unsigned short segment;
    int start;
    int end;
    int decoded;
    int index;

    if (((D_2425A4 + 1) & 0x0F) == D_2425A0) {
        return 0;
    }

    decoded = networkIntegrityDecodePrimaryChallengeRange_Metropolis(
        challengeWord, &start, &end, &segment);

    for (index = 0; index < 16; ++index) {
        unsigned char *record = D_257D40 + index * 0x14;

        if (*(int *)(record + 0x08) == start &&
            *(int *)(record + 0x0C) == end) {
            return 0;
        }
    }

    if (outStart != 0) {
        *outStart = start;
        *outEnd = end;
        *outSegment = segment;
        *outMode = (unsigned char)decoded;
    }
    return 1;
}

/* networkIntegrityQueuePrimaryChallenge  59 instructions
 * contract : queue one nonzero primary word and return its packed token low byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the token ORs an unmasked shifted generation counter with the cursor;
 *            return zero can therefore mean either failure or a queued token whose
 *            low byte wrapped to zero
 *
 * Writes the decoded range into the current 0x14-byte record.  Mode zero selects
 * start as the expected word; nonzero mode selects end.  The signed-halfword token
 * combines the low cursor bits with generation<<6, after which generation advances
 * without masking and the write cursor wraps modulo sixteen.
 */
unsigned char networkIntegrityQueuePrimaryChallenge_Metropolis(int challengeWord)
{
    unsigned short segment;
    unsigned char mode;
    int start;
    int end;
    int writeIndex;
    unsigned short packed;
    short token;
    unsigned char *record;

    if (challengeWord == 0) {
        return 0;
    }
    if (!networkIntegrityCanQueuePrimaryChallenge_Metropolis(
            challengeWord, &start, &end, &segment, &mode)) {
        return 0;
    }

    writeIndex = D_2425A4;
    record = D_257D40 + writeIndex * 0x14;
    packed = (unsigned short)writeIndex
           | (unsigned short)((unsigned short)D_2425A8 << 6);
    token = (short)packed;

    record[0x01] = mode;
    *(int *)(record + 0x08) = start;
    *(int *)(record + 0x0C) = end;
    *(int *)(record + 0x04) = mode == 0 ? start : end;

    ++D_2425A8;
    D_2425A4 = (writeIndex + 1) & 0x0F;
    record[0x00] = (unsigned char)segment;
    *(short *)(record + 0x02) = token;
    *(int *)(record + 0x10) = -1;

    return (unsigned char)token;
}
