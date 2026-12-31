// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DE1E4

extern void *vaGuberGetObjectByMoby_Metropolis(void *moby);
extern int guberObjectIsLocallyOwned_Metropolis(void *object);
extern int D_001DE1E4;

int guberMobyIsLocallyControlled_Metropolis(void *moby)
{
    unsigned char *object = vaGuberGetObjectByMoby_Metropolis(moby);
    unsigned char *next;
    int owned;

    if (object && (object[3] & 15) == 7 && object[0x2C])
        return *(int *)(object + 4) == D_001DE1E4;

    /* The fallback performs a fresh lookup even after a null result. */
    next = vaGuberGetObjectByMoby_Metropolis(moby);
    owned = 0;
    if (next) {
        register int result __asm__("$2") = guberObjectIsLocallyOwned_Metropolis(next) != 0;
        /* Keep the normalized value in the return register before merging. */
        __asm__ ("" : "+r"(result));
        owned = result;
    }
    return owned;
}
