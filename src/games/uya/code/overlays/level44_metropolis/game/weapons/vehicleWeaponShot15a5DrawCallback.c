/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Weapons Subsystem: Vehicle Weapon Shot 0x15A5 Draw Callback
 *
 * Submits effect texture quad primitive for active non-terminal states.
 */

extern void *g_vehicleShot15a5DrawDescriptor;
void renderDrawDefaultEffectTexQuad_Metropolis(const void *pos, void *desc, int count);

void vehicleWeaponShot15a5DrawCallback_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD)
        return;
    renderDrawDefaultEffectTexQuad_Metropolis(
        (const void *)(moby + 0x10), g_vehicleShot15a5DrawDescriptor, 1);
}
