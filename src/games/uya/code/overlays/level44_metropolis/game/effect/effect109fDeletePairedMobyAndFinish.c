// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

typedef unsigned char u8;
typedef unsigned short u16;
extern u8 D_00242AB0[16];
extern void vaSoundPlayByOClassFunc_Metropolis(int, int, u8 *, int);
/* Local EE argument order for the two bursts. The eight floats use
 * f12 through f19 independently of the integer argument slots. */
extern void emitPairedImpact(u8 *, int, const void *, float, float, float, float, float,
    int, float, float, int, int, int, int, float, int, int)
    __asm__("effectEmitImpactBurst_Metropolis");
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);

void effect109fDeletePairedMobyAndFinish_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);

    vaSoundPlayByOClassFunc_Metropolis(3, 0, obj, 0x109e);
    emitPairedImpact(obj, 15, D_00242AB0,
        3.0f, 7.0f, 4.0f, 7.0f, -1.0f, 255, -1.0f, 1.0f, 180, 0, 0, 35, 1.0f, 0, 3);
    emitPairedImpact(*(u8 **)(p + 624), 15, D_00242AB0,
        3.0f, 7.0f, 4.0f, 7.0f, -1.0f, 255, -1.0f, 1.0f, 180, 0, 0, 35, 1.0f, 0, 3);

    vaMobyDeleteFunc_Metropolis(*(u8 **)(p + 624));
    *(u8 **)(p + 624) = 0;
    mobySetStateAndRememberPrevious_Metropolis(obj, 37, -1);
    *(u16 *)(obj + 52) = (*(u16 *)(obj + 52) | 0x41) & ~0x1000;
    *(int *)(obj + 152) = 0;
    soundStopHandlesForOwner_Metropolis(obj, 1);
}
