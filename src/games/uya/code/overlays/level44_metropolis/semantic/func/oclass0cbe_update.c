/* oClass 0x0cbe team-objective aggregate controller.
 * Task 13 semantic reconstruction -- not linked. UI popup helper stays external.
 */
#include "uya_overlay_types.h"

extern unsigned char *g_matchRules;                 /* 0x2417c0 */
extern unsigned char *g_matchTeamControlTable;      /* 0x34f4ec */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;  /* 0x2485dc */
extern unsigned short *g_mobyGroupEntryLists[];     /* 0x28eaa0 */
extern int g_mobyGroupIndexLimit;                   /* 0x248618 */
extern int *g_playerCount;                          /* 0x2412a0 */

extern void queueDeferredCallback_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void oClass0cbeDrawPrepCallback_Metropolis(Moby *moby);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void guberMobyEnsureStatic_Metropolis(Moby *moby);
extern float randomAngleRadians_Metropolis(void);
extern void *mobyGetPVarStateObject_Metropolis(Moby *moby);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void *vaGetMissionDef_Metropolis(int index);
extern void uiShowPopupMessage_Metropolis(
    int messageId, int duration, unsigned int localPlayerIndex);
extern int mobyCountActiveInStateOrPVarGate_Metropolis(
    int group, int state, int usePVarGate);

#define OCB_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define OCB_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define OCB_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define OCB_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define OCB_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))

static void oClass0cbeAddGroupStateValues(
    unsigned char *pvars, float *aggregate, int useFloatValue)
{
    unsigned int group = OCB_U32(pvars, 0xB0);
    unsigned short *cursor = g_mobyGroupEntryLists[group];

    while ((group & 0xFFu) != 0xFFu &&
           (int)group <= g_mobyGroupIndexLimit && cursor != 0) {
        Moby *child;
        void *state;
        if (OCB_I16(cursor, -2) < 0 &&
            cursor != g_mobyGroupEntryLists[group])
            break;
        child = (Moby *)(vaBEGIN_MOBY_PTR_Metropolis +
                         (*cursor++ & 0x7FFFu) * 0x100);
        if (child == 0)
            break;
        state = mobyGetPVarStateObject_Metropolis(child);
        if (state != 0) {
            if (useFloatValue)
                *aggregate += OCB_F32(state, 0x00);
            else
                *aggregate += (float)OCB_I16(state, 0x04);
        }
        group = OCB_U32(pvars, 0xB0);
    }
}

static void oClass0cbeAddLinkedStateValue(
    unsigned char *pvars, float *aggregate, int useFloatValue)
{
    int index = OCB_I32(pvars, 0xB4);
    if (index >= 0) {
        void *state = mobyGetPVarStateObject_Metropolis(
            (Moby *)(vaBEGIN_MOBY_PTR_Metropolis + index * 0x100));
        if (state != 0) {
            if (useFloatValue)
                *aggregate += OCB_F32(state, 0x00);
            else
                *aggregate += (float)OCB_I16(state, 0x04);
        }
    }
}

/* oClass0cbeUpdate_Metropolis  416 instructions
 * contract : initialize the team-control slot, aggregate linked objective
 *            maximum/current values, notify threshold changes, and time activation
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : match rules, control-table indices, group lists, linked moby index,
 *            and player pointers are trusted; popup drawing remains UI-owned
 */
void oClass0cbeUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int i;

    if (moby->state != 0)
        queueDeferredCallback_Metropolis(oClass0cbeDrawPrepCallback_Metropolis, moby);

    if (moby->state == 0) {
        int slot = 0;
        if (OCB_U8(g_matchRules, 0x190) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        guberMobyEnsureStatic_Metropolis(moby);
        moby->state = 1;
        moby->updateDist = 0xFF;
        moby->drawDist = 0x1FF;
        OCB_I32(pvars, 0x18) = 0;
        OCB_F32(pvars, 0x04) = randomAngleRadians_Metropolis();
        OCB_F32(pvars, 0x08) = randomAngleRadians_Metropolis();
        OCB_I32(pvars, 0xC4) = 1;
        OCB_I32(pvars, 0xC0) = 600;
        OCB_I32(pvars, 0xB8) = 0;

        for (slot = 0; slot < 8; ++slot) {
            int index = OCB_I32(g_matchTeamControlTable, 0x40 + slot * 4);
            if ((Moby *)(vaBEGIN_MOBY_PTR_Metropolis + index * 0x100) == moby)
                break;
        }
        if (slot >= 8)
            slot = 0;
        OCB_F32(g_matchTeamControlTable, 0x108 + slot * 4) = 100.0f;
        OCB_F32(g_matchTeamControlTable, 0x148 + slot * 4) = 100.0f;
        OCB_F32(g_matchTeamControlTable, 0x128 + slot * 4) = 100.0f;
        for (i = 0; i < 4; ++i) {
            OCB_I32(pvars, 0x44 + i * 8) = 0;
            OCB_I32(pvars, 0x48 + i * 8) = 0;
            OCB_I32(pvars, 0x150 + i * 8) = 0;
            OCB_I32(pvars, 0x154 + i * 8) = 0;
        }
        for (i = 0; i < 6; ++i) {
            OCB_I32(pvars, 0x90 + i * 4) = 0;
            OCB_I32(pvars, 0x170 + i * 4) = 0;
        }
        OCB_I32(pvars, 0x1C) = slot;
        OCB_I32(pvars, 0x68) = -1;
        OCB_I32(pvars, 0x24) = 0;
        OCB_I32(pvars, 0x188) = 0;
        OCB_I32(pvars, 0x11C) = 0;
        OCB_I32(pvars, 0x18C) = 0;
        OCB_I32(pvars, 0x74) = 0;
        OCB_I32(pvars, 0x190) = 0;
        OCB_I32(pvars, 0x78) = 0;
        return;
    }

    if (moby->state == 1) {
        int slot = OCB_I32(pvars, 0x1C);
        float *maximum = (float *)(g_matchTeamControlTable + 0x108 + slot * 4);
        *maximum = 0.0f;
        if (OCB_U8(g_matchRules, 0x194) != 0)
            oClass0cbeAddGroupStateValues(pvars, maximum, 0);
        oClass0cbeAddLinkedStateValue(pvars, maximum, 0);
        OCB_F32(g_matchTeamControlTable, 0x148 + slot * 4) = *maximum;
        OCB_F32(g_matchTeamControlTable, 0x128 + slot * 4) = *maximum;
        moby->state = 2;
        return;
    }

    if (moby->state == 2) {
        int slot = OCB_I32(pvars, 0x1C);
        float *current = (float *)(g_matchTeamControlTable + 0x148 + slot * 4);
        int thresholdCrossed = 0;

        *current = 0.0f;
        if (OCB_U8(g_matchRules, 0x194) != 0)
            oClass0cbeAddGroupStateValues(pvars, current, 1);
        oClass0cbeAddLinkedStateValue(pvars, current, 1);
        vaFastDecTimeInt_Metropolis((int *)(pvars + 0xC0));

        if (OCB_I32(g_matchRules, 0x180) == 0 &&
            *current != OCB_F32(g_matchTeamControlTable, 0x128 + slot * 4)) {
            if (OCB_I32(pvars, 0xC4) == 1 &&
                *current < OCB_F32(g_matchTeamControlTable, 0x108 + slot * 4) * 0.2f) {
                OCB_I32(pvars, 0xC4) = 0;
                thresholdCrossed = 1;
            }
            if ((OCB_I32(pvars, 0xC4) != 0 && OCB_I32(pvars, 0xC0) == 0) ||
                thresholdCrossed) {
                int team = OCB_I32(g_matchTeamControlTable, 0x88 + slot * 4);
                OCB_I32(pvars, 0xC0) = 0xA8C;
                for (i = 0; i < *g_playerCount; ++i) {
                    unsigned char *player =
                        (unsigned char *)vaGetMissionDef_Metropolis(i);
                    if (player != 0 && OCB_I32(player, 0x2548) == team) {
                        uiShowPopupMessage_Metropolis(
                            thresholdCrossed ? 0x1160 : 0x115F,
                            -1, OCB_U8(player, 0x24C9));
                    }
                }
            }
        }

        if (OCB_I32(pvars, 0x40) != 0) {
            if (mobyCountActiveInStateOrPVarGate_Metropolis(
                    OCB_I32(pvars, 0xAC), 7, 0) != 0)
                OCB_I32(pvars, 0xBC) = 0;
            else
                OCB_I32(pvars, 0xBC)++;
        }
    }
}
