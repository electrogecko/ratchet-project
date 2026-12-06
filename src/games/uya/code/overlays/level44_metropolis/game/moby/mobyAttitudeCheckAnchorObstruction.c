/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Moby Subsystem: Anchor Obstruction Transform Check
 *
 * Applies linked transform against anchor state and flags bit 6 on collision.
 */

extern int mobyApplyLinkedTransformState_Metropolis(Moby *m, void *state,
                                                    float *posIn, float *rotIn,
                                                    float *posOut, float *rotOut);

void mobyAttitudeCheckAnchorObstruction_Metropolis(Moby *m, void *anchor)
{
    unsigned char *a = (unsigned char *)anchor;
    void *state = *(void **)(a + 0x88);

    if (state == 0) {
        return;
    }

    if (mobyApplyLinkedTransformState_Metropolis(m, state,
                                                 m->position, m->rotation,
                                                 m->position, m->rotation) == 0) {
        return;
    }
    *(unsigned int *)(a + 0x94) |= 0x40;
}
