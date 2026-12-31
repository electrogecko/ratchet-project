// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void effectMultiTargetLinkUpdateSlot_Metropolis(u8 *, int);
extern void vaRegisterDrawFunction_Metropolis(void (*)(u8 *), u8 *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern void effectMultiTargetLinkDeferredDraw_Metropolis(u8 *);

void effectMultiTargetLinkUpdate_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);

    if (!obj[32]) {
        int i;
        for (i = 0; i < *(int *)(p + 676); i++) {
            u8 *slot = p + i * 224;
            u8 *a = *(u8 **)(slot + 208);
            u8 *b;
            register int dead __asm__("$5") = 254;
            register int removed __asm__("$4");

            /* The first endpoint is required. The second is optional. */
            if (!a)
                goto invalid;
            removed = 253;
            if (a[32] == dead || a[32] == removed || (*(unsigned short *)(a + 52) & 2) ||
                ((b = *(u8 **)(slot + 200)) &&
                 (b[32] == dead || b[32] == removed || (*(unsigned short *)(b + 52) & 2)))) {
            invalid:
                mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
            } else {
                effectMultiTargetLinkUpdateSlot_Metropolis(obj, i);
                vaRegisterDrawFunction_Metropolis(effectMultiTargetLinkDeferredDraw_Metropolis, obj);
            }
        }
    } else {
        vaMobyDeleteFunc_Metropolis(obj);
    }
}
