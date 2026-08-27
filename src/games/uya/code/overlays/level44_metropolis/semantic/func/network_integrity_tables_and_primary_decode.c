/* Network-integrity range-table setup and primary challenge decoding.
 * Task 13 semantic reconstruction -- not linked.
 */

typedef struct NetworkIntegrityRange {
    int start;
    int end;
} NetworkIntegrityRange;

extern unsigned char D_3A0178[];       /* 0x3a0178, 0x330-byte template */
extern short D_3A017C;                 /* secondary range count */
extern short D_3A017E;                 /* primary range count */
extern int D_3A0180;                   /* secondary ranges' total span */
extern int D_3A0184;                   /* primary ranges' total span */
extern NetworkIntegrityRange D_3A0188[];
extern NetworkIntegrityRange D_3A0318[];
extern unsigned char vaWeaponsPvar_Metropolis[]; /* 0x3ba090 */
extern unsigned char D_3BAD10[];
extern int D_25B968;
extern int D_25B96C;
extern int D_1A6C0C[192];
extern int D_2425B4;

extern void func_0x00129e18(
    int arg0, int arg1, int arg2, void *arg3, int arg4,
    void *arg5, int arg6, int arg7, int arg8);
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern long long func_0x001306f8(int span, unsigned int selector);

/* networkIntegrityInitChallengeTables  114 instructions
 * contract : register/copy integrity metadata, normalize both range tables,
 *            and recount occupied challenge sources
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the opaque registration helper has nine live arguments, including
 *            a stack argument; range lengths are accumulated without guarding
 *            against an aligned end preceding its aligned start
 *
 * The two appended primary ranges cover the weapon pvar block and a runtime
 * range supplied through 0x25b968/0x25b96c.  Both tables round starts upward
 * and ends downward to four-byte boundaries before their total spans are
 * computed.  The occupancy count scans exactly 192 words.
 */
void networkIntegrityInitChallengeTables_Metropolis(void)
{
    unsigned char setupScratch[16];
    int oldPrimaryCount = D_3A017E;
    int index;

    func_0x00129e18(
        0x2403C8, 5, 0, setupScratch, 16, D_3A0178, 0x1A0, 0, 0);
    memCopy_Metropolis((void *)0x228880, D_3A0178, 0x330);

    D_3A0318[oldPrimaryCount].start = (int)vaWeaponsPvar_Metropolis;
    D_3A0318[oldPrimaryCount].end = (int)D_3BAD10;
    D_3A0318[oldPrimaryCount + 1].start = D_25B968;
    D_3A0318[oldPrimaryCount + 1].end = D_25B96C;
    D_3A017E = (short)(oldPrimaryCount + 2);

    D_3A0184 = 0;
    for (index = 0; index < D_3A017E; ++index) {
        int start = (D_3A0318[index].start + 3) & -4;
        int end = D_3A0318[index].end & -4;

        D_3A0318[index].start = start;
        D_3A0318[index].end = end;
        D_3A0184 += end - start;
    }

    D_3A0180 = 0;
    for (index = 0; index < D_3A017C; ++index) {
        int start = (D_3A0188[index].start + 3) & -4;
        int end = D_3A0188[index].end & -4;

        D_3A0188[index].start = start;
        D_3A0188[index].end = end;
        D_3A0180 += end - start;
    }

    D_2425B4 = 0;
    for (index = 0; index < 192; ++index) {
        if (D_1A6C0C[index] != 0)
            ++D_2425B4;
    }
}

/* networkIntegrityDecodePrimaryChallengeRange  132 instructions
 * contract : decode a challenge word into a possibly wrapped primary range and
 *            its sixteen-bit source-range selector
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all output pointers and a nonzero primary-range count are assumed;
 *            the odd high-address encoding deliberately returns start > end
 *
 * Odd words encode an eight-byte-granular quotient/remainder pair.  Quotients
 * above 0x02000000 are rebased and classified as mode one, with the computed
 * length added to start rather than end.  Even words use bits 4..19 to sample
 * the concatenated primary ranges, align that result to eight bytes, then add
 * a size derived from the total span and bits 20..31.  Crossing either endpoint
 * skips each gap between adjacent ranges, wrapping the range index modulo count.
 */
int networkIntegrityDecodePrimaryChallengeRange_Metropolis(
    int challengeWord, int *outStart, int *outEnd, unsigned short *outSegment)
{
    if ((challengeWord & 1) != 0) {
        unsigned int payload = (unsigned int)challengeWord >> 1;
        int start = (int)((payload / 0x1E1u) * 8u);
        int length = (int)(((payload % 0x1E1u) + 1u) * 8u);

        if (start > 0x02000000) {
            int adjusted = start - 0x02000000;

            *outStart = adjusted + length;
            *outEnd = adjusted;
            *outSegment = 0xFFFF;
            return 1;
        }

        *outStart = start;
        *outEnd = start + length;
        *outSegment = 0xFFFF;
        return 0;
    }

    {
        unsigned long long sampled = (unsigned long long)func_0x001306f8(
            D_3A0184, ((unsigned int)challengeWord >> 4) & 0xFFFFu);
        int current = 0;
        int start = ((int)(sampled >> 16) & -8) + D_3A0318[0].start;
        int end;

        while (start >= D_3A0318[current].end) {
            int next = (current + 1) % D_3A017E;

            start += D_3A0318[next].start - D_3A0318[current].end;
            current = next;
        }

        end = start + (D_3A0184 >> 11) * 0x808
            + (int)((unsigned int)challengeWord >> 20) * 0x100;
        while (end >= D_3A0318[current].end) {
            int next = (current + 1) % D_3A017E;

            end += D_3A0318[next].start - D_3A0318[current].end;
            current = next;
        }

        *outStart = start;
        *outEnd = end;
        *outSegment = (unsigned short)current;
        return 0;
    }
}
