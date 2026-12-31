// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct Moby Moby;
extern Moby *D_002485E0;
extern Moby *D_00261028[256];

void mobyRegisterTrackedMoby_Metropolis(Moby *obj, int slot)
{
    if (obj > D_002485E0 && slot == -1)
        return;

    if (slot == -1) {
        int i;
        for (i = 255; i >= 0; i--) {
            if (!D_00261028[i] || D_00261028[i] == obj) {
                D_00261028[i] = obj;
                break;
            }
        }
    } else {
        D_00261028[slot] = obj;
    }
}
