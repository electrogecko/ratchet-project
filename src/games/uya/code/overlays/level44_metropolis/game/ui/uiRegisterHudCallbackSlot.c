// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    void *callback;
    void *context;
} Slot;

typedef struct {
    char gap[0x24de0];
    Slot slots[3];
} Hud;

extern Hud *D_00242BD0;

int uiRegisterHudCallbackSlot_Metropolis(void *callback, void *context, unsigned index)
{
    Hud *hud = D_00242BD0;

    if (hud && index < 3) {
        hud->slots[index].callback = callback;
        hud->slots[index].context = context;
        return 1;
    }
    return 0;
}
