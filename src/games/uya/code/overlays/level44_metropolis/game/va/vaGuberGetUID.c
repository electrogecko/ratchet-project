/* shelf-compile-profile: opt_stack */
typedef unsigned int u32;
#define NULL 0

extern u32 *vaGuberGetObjectByMoby_Metropolis(void *);

u32 vaGuberGetUID_Metropolis(void *moby) {
    u32 *obj = vaGuberGetObjectByMoby_Metropolis(moby);
    if (obj != NULL) {
        return *obj;
    }
    return 0xFFFFFFFFU;
}
