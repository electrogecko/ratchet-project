/* shelf-compile-profile: opt_stack */
typedef struct {
    unsigned char pad0[844];
    int f34c;
    int f350;
    int f354[7];
} Pad;

extern Pad g_padStates_Metropolis;

int padGetHeldMask_Metropolis(Pad *a0) {
    if (a0 != 0) {
        return a0->f354[(a0->f34c + 6) % 7];
    }
    return g_padStates_Metropolis.f354[(g_padStates_Metropolis.f34c + 6) % 7];
}
