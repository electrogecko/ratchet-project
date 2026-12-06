/* Mine-target event resolver
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern Moby *g_mobyPoolStart;                                         /* 0x2485dc */
extern short g_mineTargetMobyIndices_Metropolis[][64];                 /* 0x2901f8, 0x80 stride */

/* func_003DC1F0  115 instructions
 * contract : (owner,event) -> void; pack player mine-grid coordinates, advance its 13-bit epoch, and publish the lowest-score target value after eight valid matches
 * confidence: high -- player gates, byte-coordinate wrapping, packed word, signed epoch wrap, index list, live-moby/pvar gates, lowest-score selection, threshold, and float stores are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * risks    : the event pointer, owner pvar chain, player index, signed moby indexes, and per-player list count are unchecked
 */
void func_003DC1F0(Moby *owner, unsigned char *event)
{
    unsigned char *ownerPvar = (unsigned char *)owner->pVar;
    unsigned char *player = *(unsigned char **)(ownerPvar + 0x2C);
    unsigned int phase;
    unsigned int row;
    int playerIndex;
    int epoch;
    short *indices;
    Moby *selected = 0;
    int selectedScore = 0;
    int validCount = 0;
    int i;

    if (player == 0 || player[0x1A14] == 0)
        return;

    phase = player[0x44EE];
    row = player[0x44ED] + (phase == 3 ? 2u : 1u);
    if (event[3] != 8)
        return;

    *(unsigned int *)(event + 0x08) =
        ((unsigned int)*(unsigned short *)(player + 0x44F2) << 16) |
        ((row & 0xFF) << 8) | ((phase + 1) & 3);

    epoch = *(short *)(player + 0x44F2) + 1;
    {
        int quotientSource = epoch < 0 ? epoch + 8191 : epoch;
        epoch -= (quotientSource >> 13) << 13;
    }
    *(short *)(player + 0x44F2) = (short)epoch;

    playerIndex = *(int *)(player + 0x2544);
    indices = g_mineTargetMobyIndices_Metropolis[playerIndex];
    for (i = 1; i <= indices[0]; ++i) {
        Moby *candidate = (Moby *)((unsigned char *)g_mobyPoolStart +
            ((int)indices[i] << 8));
        unsigned char *pvar;
        int score;

        if (candidate == 0 || candidate->state == 0xFE ||
            candidate->state == 0xFD || candidate->pVar == 0)
            continue;
        pvar = (unsigned char *)candidate->pVar;
        if (*(short *)(pvar + 0x7C) != playerIndex)
            continue;
        score = *(int *)(pvar + 0x5C);
        ++validCount;
        if (selected == 0 || score < selectedScore) {
            selected = candidate;
            selectedScore = score;
        }
    }

    if (validCount >= 8) {
        *(float *)(event + 0x0C) =
            (float)*(short *)((unsigned char *)selected->pVar + 0x7E);
    } else {
        *(float *)(event + 0x0C) = -1.0f;
    }
}
