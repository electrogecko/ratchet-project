/* Scored master selection (Task 13, semantic reconstruction -- not linked).
 *
 * The other half of master election. guberMobyChooseSeededMaster picks a master
 * from the UID alone, with no regard for game state; this one picks the *nearest
 * suitable* player, scoring candidates by distance with penalties.
 *
 * Two different policies coexisting is worth noting on its own: a deterministic
 * one that needs no agreement, and a state-dependent one that presumably runs
 * only where a single peer decides.
 */
#include "proposed/guber.h"

extern void *g_playerSlots[8];   /* 0x2494a0 */

/* Score penalties, all reached %gp_rel and all unnamed in the symbol file. They
 * sit alongside the event broker (0x1dac40) and the net context copy (0x1dac44),
 * so this whole neighbourhood is guber networking state -- see
 * decomp_notes/gp_relative_globals.md and task 14. */
extern float g_guberPenaltyA_1DAC4C;   /* added for two different moby flags   */
extern float g_guberPenaltyB_1DAC50;   /* added when the +0x19e6 marker is 0x14 */
extern float g_guberPenaltyC_1DAC54;   /* added when player +0x2528 is set      */

extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);
extern float sqrtf(float x);

/* guberMobyChooseNextMaster  199 instructions
 * contract : (GuberMobyObject *o, float *outBestScore, float *outCurrentScore)
 *            -> int, the winning player's id, or -1
 * confidence: high on structure and scoring; the +0x19e6 marker test is opaque for
 *            the same reason as its +0x19e4 sibling
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none, but see the decode note.
 *
 * RESOLVED. This function once contained an instruction the disassembler printed
 * as `c1 0x44`. It was decoded by hand here as `sqrt.s $f1, $f0` -- raw word
 * 0x46000044: COP1, fmt S, ft 0, fs $f0, fd $f1, function 4 = SQRT.
 *
 * Task 14 has since fixed the toolchain and all 34 such sites across the overlay
 * now print `sqrt.s` directly, so the split assembly reads correctly and this note
 * is history rather than instruction. Worth keeping only because it records why
 * $f1 holds a distance rather than a squared distance from that point on.
 *
 * Radius comes from the moby's own byte at +0x30, with 0xFF meaning 1024.0f rather
 * than 255.0f -- a sentinel, not a value. Candidates beyond the radius are rejected
 * on the *squared* distance so the square root is only taken for survivors.
 *
 * Both output scores start at radius + 1.0f, i.e. deliberately worse than any
 * achievable score, so "nothing found" is representable without a separate flag.
 *
 * Scores are clamped to the radius before comparison, which means a heavily
 * penalised near player and a distant one can tie at the cap. First-past-the-post
 * on `<` then keeps the earlier slot. Deterministic, but only given the same
 * player table -- unlike the seeded path, this one depends on live positions.
 *
 * outCurrentScore receives the score of the slot named by masterPeer, so a caller
 * can compare the incumbent against the winner rather than just taking the best.
 * That is the shape of a hysteresis check, and it is why this function reports two
 * numbers instead of one.
 */
int guberMobyChooseNextMaster_Metropolis(GuberMobyObject *o,
                                         float *outBestScore,
                                         float *outCurrentScore)
{
    unsigned char *moby = (unsigned char *)o->moby;
    unsigned char radiusByte = moby[0x30];
    float radius = (float)radiusByte;
    float radiusSq;
    int best = -1;
    int i;

    if (radiusByte == 0xFF) {
        radius = 1024.0f;
    }
    radiusSq = radius * radius;

    *outBestScore = radius + 1.0f;
    *outCurrentScore = radius + 1.0f;

    for (i = 0; i < 8; i++) {
        unsigned char *player = (unsigned char *)g_playerSlots[i];
        float distSq, score, plain;
        int kind;

        if (player == 0) {
            continue;
        }

        distSq = vecDistanceSquared_Metropolis((const float *)(player + 0xA0),
                                               (const float *)(moby + 0x10));
        if (!(distSq < radiusSq)) {
            continue;
        }

        score = sqrtf(distSq);   /* the `c1 0x44` instruction; see risks above */
        plain = score;

        /* Two mutually exclusive penalties keyed on the player's kind at +0x2548
         * and on two different bits of the moby's flag byte at +0xbe. Both add the
         * same constant, so the pair of flags selects *which* kind is penalised
         * rather than by how much. */
        kind = *(int *)(player + 0x2548);
        if (kind == 0) {
            if (moby[0xBE] & 0x10) {
                score = score + g_guberPenaltyA_1DAC4C;
            }
        } else if (kind == 1) {
            if (moby[0xBE] & 0x08) {
                score = plain + g_guberPenaltyA_1DAC4C;
            }
        }

        if (playerDecodeStateMarker_Metropolis(player + 0x19E6) == 0x14) {
            score = score + g_guberPenaltyB_1DAC50;
        }
        if (*(int *)(player + 0x2528) != 0) {
            score = score + g_guberPenaltyC_1DAC54;
        }

        if (radius < score) {
            score = radius;          /* clamp; ties at the cap are possible */
        }

        if (i == o->masterPeer) {
            *outCurrentScore = score;
        }

        if (score < *outBestScore) {
            *outBestScore = score;
            best = i;
        }
    }

    /* The winner must still pass the ordinary eligibility test -- the same +0x19e4
     * marker against 0x92 that the seeded path uses. So distance decides who is
     * preferred, and eligibility decides whether the answer stands at all. */
    if ((unsigned int)best < 8u && g_playerSlots[best] != 0) {
        unsigned char *player = (unsigned char *)g_playerSlots[best];
        void *rec;

        if (playerDecodeStateMarker_Metropolis(player + 0x19E4) != 0x92) {
            rec = *(void **)(player + 0x2558);
            if (rec != 0 && *(int *)((char *)rec + 0x04) != 0) {
                return *(int *)(*(char **)(player + 0x2558));
            }
        }
    }
    return -1;
}
