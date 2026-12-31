// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "uya_overlay_types.h"

extern Moby *D_002485DC;
extern int g_34f4ec[];
extern int gatlingTurretIsLinkedControlMoby_Metropolis(Moby *);

int gatlingTurretGetLinkedControlTeamValue_Metropolis(char *turret)
{
    int value = -1;
    int id = *(int *)(turret + 0x238);

    if (id >= 0 && gatlingTurretIsLinkedControlMoby_Metropolis(D_002485DC + id)) {
        /* Both the index and the table are reloaded after the class check. */
        register unsigned offset __asm__("$3") = *(int *)(turret + 0x238) * sizeof(Moby);
        register Moby *base __asm__("$6") = D_002485DC;
        Moby *obj = (Moby *)(offset + (unsigned)base);
        int *data = (int *)obj->pVar;
        register int *state __asm__("$5") = (int *)g_34f4ec[0];

        state += data[7];
        value = state[34];
    }
    return value;
}
