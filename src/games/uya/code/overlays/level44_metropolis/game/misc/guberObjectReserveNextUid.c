// shelf-compile-profile: g32_opt_stack_noczd_ps2eeas_g32
extern char *D_002494E0[8], *D_00249500[8];
extern int D_00246080[8], D_249A74;
extern unsigned guberObjectPackUid_Metropolis(int, int, int);

unsigned guberObjectReserveNextUid_Metropolis(int slot, int owner)
{
    char *head = D_002494E0[slot];
    if (owner == -1) owner = D_249A74;
    if (head) return guberObjectPackUid_Metropolis(slot, owner, (head - D_00249500[slot]) / D_00246080[slot]);
    return 0xffffffffu;
}
