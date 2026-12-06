/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned short u16;
struct GlobalStateObj {
    u8 pad[0x1E];
    u16 flags;
};
extern void *g_globalStateMoby_Metropolis[];
extern struct GlobalStateObj *mobyGetPVarStateObject_Metropolis(void *);
int globalStateObjectHasFlag2_Metropolis(void) {
    struct GlobalStateObj *o = mobyGetPVarStateObject_Metropolis(g_globalStateMoby_Metropolis[0]);
    if (o != 0 && (o->flags & 2) != 0) return 1;
    return 0;
}
