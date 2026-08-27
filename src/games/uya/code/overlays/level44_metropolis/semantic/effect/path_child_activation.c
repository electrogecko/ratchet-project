/* Path-controller inactive-child lookup and team activation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc */
extern int g_mobyGroupIndexLimit;                   /* 0x248618 */
extern unsigned short *g_mobyGroupEntryLists[];    /* 0x28eaa0 */

#define MOBY_STATE    0x0020
#define MOBY_PVAR     0x0068
#define MOBY_OCLASS   0x00AA
#define MOBY_STRIDE   0x0100

static unsigned char *effectPathMobyFromIndex(unsigned int index)
{
    return vaBEGIN_MOBY_PTR_Metropolis + index * MOBY_STRIDE;
}

/* effectPathFindInactiveChildByOClass  332 bytes / 83 instructions
 * contract : (void *controller, short oClass) -> void *
 * confidence: high
 * matchable: unlikely -- branch-likely chain traversal and final `xori`/`movz` selection
 * risks    : group-list encoding is named structurally; producer semantics are outside this pair
 *
 * ## ONLY STATES 0x25 AND 0x26 ARE "INACTIVE"
 *
 * The unsigned test `(state - 0x25) < 2` accepts exactly those two byte states.  Every other
 * state is ignored in both the encoded group chain and the fixed eight-handle list.
 *
 * ## 109f HAS A THREE-LEVEL PRIORITY RULE
 *
 * For ordinary oClasses the first group-chain match returns immediately.  For `0x109f`, the
 * first matching chain child is remembered, but scanning continues until one whose pvar
 * `+0x2b8 == -1` is found.  If none is unassigned, the eight fixed handles at controller pvar
 * `+0x10` are searched next.  Only after that list also fails is the remembered assigned child
 * returned.  Flattening the two sources changes which child is activated.
 *
 * ## NEGATIVE PREDECESSOR HALFWORDS TERMINATE A CHAIN EXCEPT AT ITS HEAD
 *
 * Each group cursor points at 16-bit moby indices. A negative halfword immediately before the
 * cursor ends traversal unless the cursor still equals the group's table head.  Entry bit 15 is
 * masked before converting the remaining index to a 0x100-byte moby pointer.  Group values with
 * low byte 0xff, values above the live limit, null cursors, and moby-base null all end this tier.
 */
void *effectPathFindInactiveChildByOClass_Metropolis(void *controllerPtr, short oClass)
{
    unsigned char *controller = (unsigned char *)controllerPtr;
    unsigned char *pvars = *(unsigned char **)(controller + MOBY_PVAR);
    unsigned int groupIndex = *(unsigned int *)(pvars + 0x00);
    unsigned char *remembered109f = 0;
    unsigned char *child;
    unsigned short *cursor;
    int i;

    if (groupIndex != 0xFFFFFFFFu) {
        cursor = g_mobyGroupEntryLists[groupIndex];
        while ((groupIndex & 0xFFu) != 0xFFu
               && (int)groupIndex <= g_mobyGroupIndexLimit
               && cursor != 0) {
            if (*(short *)(cursor - 1) < 0
                && cursor != g_mobyGroupEntryLists[groupIndex]) {
                break;
            }

            child = effectPathMobyFromIndex((unsigned int)(*cursor & 0x7FFFu));
            if (child == 0) {
                break;
            }
            if (*(short *)(child + MOBY_OCLASS) == oClass
                && (unsigned int)(child[MOBY_STATE] - 0x25u) < 2u) {
                if (oClass != 0x109F) {
                    return child;
                }
                if (remembered109f == 0) {
                    remembered109f = child;
                }
                if (*(int *)(*(unsigned char **)(child + MOBY_PVAR) + 0x2B8) == -1) {
                    return child;
                }
            }
            cursor++;
        }
    }

    for (i = 0; i < 8; i++) {
        int childIndex = *(int *)(pvars + 0x10 + i * 4);
        if (childIndex != -1) {
            child = effectPathMobyFromIndex((unsigned int)childIndex);
            if (*(short *)(child + MOBY_OCLASS) == oClass
                && (unsigned int)(child[MOBY_STATE] - 0x25u) < 2u) {
                return child;
            }
        }
    }
    return oClass == 0x109F ? remembered109f : 0;
}

/* effectPathPulseChildrenForTeam  316 bytes / 79 instructions
 * contract : (void *controller, int teamValue) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THREE COUNTS ACTIVATE THREE OCLASS-SPECIFIC POOLS
 *
 * Controller pvar counts `+0x30/+0x38/+0x34` request `109f`, `19f6`, and `1a1b` children in
 * that execution order.  Nonpositive counts skip their pool. Each successful lookup changes
 * state to `0x27`, ensuring the next lookup cannot select the same child; a lookup failure ends
 * only that pool and processing continues with the next oClass.
 *
 * ## EACH FAMILY RECEIVES DIFFERENT TEAM AND TIMER FIELDS
 *
 * `109f` stores team at `+0x2b8` and copies `+0x3d8` to `+0x34c`; `19f6` stores team at
 * `+0x1a0` and literal 500 at `+0x1c0`; `1a1b` stores team at `+0x2ac` and copies `+0x308`
 * to `+0x2e8`.  These writes happen only after a child is found.
 */
void effectPathPulseChildrenForTeam_Metropolis(void *controllerPtr, int teamValue)
{
    unsigned char *controller = (unsigned char *)controllerPtr;
    unsigned char *controllerPvars = *(unsigned char **)(controller + MOBY_PVAR);
    unsigned char *child;
    unsigned char *childPvars;
    int count109f = *(int *)(controllerPvars + 0x30);
    int count1a1b = *(int *)(controllerPvars + 0x34);
    int count19f6 = *(int *)(controllerPvars + 0x38);
    int i;

    for (i = 0; i < count109f; i++) {
        child = (unsigned char *)effectPathFindInactiveChildByOClass_Metropolis(
            controller, 0x109F);
        if (child == 0) {
            break;
        }
        childPvars = *(unsigned char **)(child + MOBY_PVAR);
        child[MOBY_STATE] = 0x27;
        *(int *)(childPvars + 0x2B8) = teamValue;
        *(int *)(childPvars + 0x34C) = *(int *)(childPvars + 0x3D8);
    }

    for (i = 0; i < count19f6; i++) {
        child = (unsigned char *)effectPathFindInactiveChildByOClass_Metropolis(
            controller, 0x19F6);
        if (child == 0) {
            break;
        }
        childPvars = *(unsigned char **)(child + MOBY_PVAR);
        child[MOBY_STATE] = 0x27;
        *(int *)(childPvars + 0x1A0) = teamValue;
        *(int *)(childPvars + 0x1C0) = 500;
    }

    for (i = 0; i < count1a1b; i++) {
        child = (unsigned char *)effectPathFindInactiveChildByOClass_Metropolis(
            controller, 0x1A1B);
        if (child == 0) {
            break;
        }
        childPvars = *(unsigned char **)(child + MOBY_PVAR);
        child[MOBY_STATE] = 0x27;
        *(int *)(childPvars + 0x2AC) = teamValue;
        *(int *)(childPvars + 0x2E8) = *(int *)(childPvars + 0x308);
    }
}
