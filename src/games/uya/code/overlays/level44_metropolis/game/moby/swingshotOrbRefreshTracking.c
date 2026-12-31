// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct {
    char pad[170];
    short oClass;
    char rest[84];
} Orb;

extern Orb *D_002485DC, *D_002485E4;
extern Orb *D_00260E28[32], *D_00260EA8[32], *D_00260F28[32], *D_00260FA8[32];

void swingshotOrbRefreshTracking_Metropolis(void)
{
    int i;
    Orb *m;

    for (i = 31; i >= 0; --i)
        D_00260E28[i] = 0;
    for (i = 31; i >= 0; --i)
        D_00260EA8[i] = 0;
    for (i = 31; i >= 0; --i)
        D_00260F28[i] = 0;
    for (i = 31; i >= 0; --i)
        D_00260FA8[i] = 0;

    for (m = D_002485DC; m < D_002485E4; ++m) {
        if (m->oClass == 0x19c4) {
            int slot;

            for (slot = 0; slot < 32; ++slot) {
                if (!D_00260E28[slot]) {
                    D_00260E28[slot] = m;
                    break;
                }
            }
        }
    }
}
