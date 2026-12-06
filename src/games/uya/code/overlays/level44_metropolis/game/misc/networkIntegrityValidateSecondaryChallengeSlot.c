/* shelf-compile-profile: opt_stack */
typedef struct {
    int f0;
    short f4;
    short f6;
    int f8;
    int fc;
} Slot;
extern Slot D_00257FC0[48];
int networkIntegrityValidateSecondaryChallengeSlot_Metropolis(int a0, int* a1) {
    int idx = a0 & 0x2f;
    if (D_00257FC0[idx].f8 == a0 && D_00257FC0[idx].f6 == -1) {
        *a1 = D_00257FC0[idx].fc;
        return 1;
    }
    return 0;
}
