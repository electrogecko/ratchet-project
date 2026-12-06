/* oClass-1a97 linked-moby activation update.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned short *D_28EAA0[];
extern int D_248618;

/* oClass1a97ActivateLinkedMobiesUpdate_Metropolis  65 instructions
 * contract : promote state-0x25 mobies from one indexed list and eight direct links
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first group index is dereferenced before range validation; direct
 *            indices have no bounds/null checks; list cursors trust sentinel layout
 *
 * Update distance becomes -1 immediately. The indexed halfword list re-reads its
 * group index every iteration, stops on low byte 0xff, signed index above the live
 * maximum, null cursor/moby, or a negative previous entry away from the list base,
 * and masks each moby index with 0x7fff. The independent +0x10 array always visits
 * exactly eight words. In both sources only state 0x25 is promoted to 0x26.
 */
void oClass1a97ActivateLinkedMobiesUpdate_Metropolis(Moby *moby)
{
    int *pvars = (int *)moby->pVar;
    int groupIndex = pvars[0];

    moby->updateDist = (char)0xFF;
    if (groupIndex != -1) {
        unsigned short *cursor = D_28EAA0[groupIndex];

        for (;;) {
            Moby *linked;

            groupIndex = pvars[0];
            if ((groupIndex & 0xFF) == 0xFF ||
                groupIndex > D_248618 || cursor == 0) {
                break;
            }
            if ((short)cursor[-1] < 0 && cursor != D_28EAA0[groupIndex])
                break;

            linked = (Moby *)((unsigned char *)vaBEGIN_MOBY_PTR_Metropolis +
                              (*cursor & 0x7FFFu) * 0x100);
            ++cursor;
            if (linked == 0)
                break;
            if ((unsigned char)linked->state == 0x25)
                linked->state = 0x26;
        }
    }

    {
        int link;

        for (link = 0; link < 8; ++link) {
            int index = pvars[4 + link];

            if (index != -1) {
                Moby *linked =
                    (Moby *)((unsigned char *)vaBEGIN_MOBY_PTR_Metropolis +
                             index * 0x100);

                if ((unsigned char)linked->state == 0x25)
                    linked->state = 0x26;
            }
        }
    }
}
