// shelf-compile-profile: g8_opt_stack_eeas_loop6_keep_g8
// shelf-hoist-only: D_001D5F30

#include "uya_overlay_types.h"

extern int D_249A74;
extern unsigned char *D_001D5F30;
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern unsigned char *vaMobyGetDamageFunc_Metropolis(Moby *moby, int mask, int flags);
extern void mobyEffectQueryStateValue_Metropolis(Moby *moby, void *damage);
extern unsigned char *vaGetDamager_Metropolis(void *source);
extern void mobyStartColorPulse_Metropolis(Moby *moby, void *pulse);

void gatlingTurretUpdateDamageTarget_Metropolis(Moby *moby)
{
    unsigned char *guber = (unsigned char *)vaGuberGetObjectByMoby_Metropolis(moby);
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (guber != 0 && *(int *)(guber + 4) != D_249A74) {
        unsigned char *damageRecord = vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);

        mobyEffectQueryStateValue_Metropolis(moby, damageRecord);
        if (damageRecord != 0 && *(void **)(damageRecord + 0x20) != 0 &&
            *(char *)(D_001D5F30 + 0x18E) == 0) {
            unsigned char *damager = vaGetDamager_Metropolis(*(void **)(damageRecord + 0x20));
            int shouldPulse;
            int enabled = 0;

            if (*(int *)(pvars + 0x230) != 0)
                enabled = *(int *)(pvars + 0x2A0) == 0;
            shouldPulse = enabled;
            if (shouldPulse && damager != 0) {
                unsigned char *vtable = *(unsigned char **)(damager + 0x14);
                int (*allowsTeam)(void *, int) =
                    *(int (**)(void *, int))(vtable + 0x1C);

                shouldPulse =
                    (allowsTeam(damager, *(int *)(pvars + 0x27C)) ^ 1) & 0xFF;
            }
            if (shouldPulse)
                mobyStartColorPulse_Metropolis(moby, pvars + 0x70);
        }
        ((unsigned char *)moby)[0xA8] = 0xFF;
    }
}
