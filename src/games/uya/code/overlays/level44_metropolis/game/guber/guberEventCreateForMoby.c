/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 *vaGuberGetObjectByMoby_Metropolis(u8 *moby);
extern u8 *vaGuberEventCreate_Metropolis(u8 *g, s32 a1, s32 a2, s32 a3);

u8 *guberEventCreateForMoby_Metropolis(u8 *moby, s32 a1, s32 a2, s32 a3) {
    u8 *g = vaGuberGetObjectByMoby_Metropolis(moby);
    return (g != 0) ? vaGuberEventCreate_Metropolis(g, a1, a2, a3) : 0;
}
