// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "uya_overlay_types.h"

extern Moby *D_002485DC;
extern unsigned short *D_28EAA0[];
extern int D_00248618;

void oClass1a97ActivateLinkedMobiesUpdate_Metropolis(Moby *moby)
{
    int *pvars;
    int initial;

    *(unsigned char *)&moby->updateDist = 0xFF;
    pvars = (int *)moby->pVar;
    initial = *pvars;
    if (initial != -1) {
        /* Retail indexes the group before validating it in the loop. */
        unsigned short *cursor = D_28EAA0[initial];

        for (;;) {
            Moby *linked;
            int groupIndex = *pvars;

            if ((groupIndex & 0xFF) == 0xFF ||
                groupIndex > D_00248618 || cursor == 0) {
                break;
            }
            if ((short)cursor[-1] < 0 && cursor != D_28EAA0[groupIndex])
                break;

            linked = (Moby *)((unsigned char *)D_002485DC +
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
                    (Moby *)(((unsigned int)index << 8) + (unsigned int)D_002485DC);

                if ((unsigned char)linked->state == 0x25)
                    linked->state = 0x26;
            }
        }
    }
}
