/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Vehicle Subsystem: Hovership Active Primary Pilot Query
 *
 * Traverses hovership pvar -> child structure -> pilot moby and checks active byte (+0x1A14).
 */

int hovershipHasActivePrimaryPilot_Metropolis(const Moby *moby)
{
    const unsigned char *pvar = (const unsigned char *)moby->pVar;
    const unsigned char *child = *(const unsigned char *const *)(pvar + 0x384);
    const unsigned char *pilot = *(const unsigned char *const *)(child + 0x2D8);

    return pilot != 0 && pilot[0x1A14] != 0;
}
