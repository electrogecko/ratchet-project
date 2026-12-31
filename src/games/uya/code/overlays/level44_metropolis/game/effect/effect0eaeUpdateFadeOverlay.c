// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void effectOClass0ea7DrawFadeOverlayCallback_Metropolis(void *moby);
extern void vaRegisterDrawFunction_Metropolis(void (*draw)(void *), void *moby);

void func_003EFAB8(unsigned char *moby)
{
    short *timers = *(short **)(moby + 0x68);
    if (!vaFastDecTimeShort_Metropolis(timers)) {
        vaFastDecTimeShort_Metropolis(timers + 2);
        vaRegisterDrawFunction_Metropolis(effectOClass0ea7DrawFadeOverlayCallback_Metropolis, moby);
    } else {
        vaMobyDeleteFunc_Metropolis(moby);
    }
}
