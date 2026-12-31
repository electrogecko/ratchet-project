// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001DAEB0 D_001DAEC0

typedef struct {
    char pad[9524];
    int *input;
} Player;

extern Player *vaGetMissionDef_Metropolis(int);
extern int uiGetPlayerRosterSlotDirty_Metropolis(int);
extern void uiClearPlayerRosterSlotDirty_Metropolis(int);
extern void uiClearPlayerRosterVisibilityState_Metropolis(int);
extern int D_001DAEB0[4], D_001DAEC0;
extern int D_00249628[4];

void uiTickPlayerRosterVisibilityState_Metropolis(int slot)
{
    Player *player = vaGetMissionDef_Metropolis(slot);

    switch (D_001DAEB0[slot]) {
    case 0:
        break;
    case 1:
        D_00249628[slot] = D_001DAEC0;
        D_001DAEB0[slot] = 2;
        break;

    case 2:
        --D_00249628[slot];
        if (uiGetPlayerRosterSlotDirty_Metropolis(slot)) {
            uiClearPlayerRosterSlotDirty_Metropolis(slot);
            uiClearPlayerRosterVisibilityState_Metropolis(slot);
            break;
        }

        if (!D_00249628[slot]) {
            if (player->input[112] & 0x10)
                ++D_001DAEB0[slot];
            else
                goto clear;
        } else if (!(player->input[112] & 0x10)) {
clear:
            D_001DAEB0[slot] = 0;
        }
        break;
    }
}
