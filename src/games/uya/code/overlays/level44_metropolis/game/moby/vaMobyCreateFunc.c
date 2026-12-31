// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7AC0

typedef unsigned char u8;
extern u8 *D_002485E0, *D_002485E4;
extern unsigned int D_002412AC;
extern int D_00248500;
extern volatile u8 D_001D7AC0;
extern void *mobyAllocPVars_Metropolis(int);
extern void mobyInitFromOClass_Metropolis(u8 *, int);
extern void memFill32_Metropolis(void *, int, int);
extern void *mobyGetLastDynamicClassRecord_Metropolis(void);

u8 *vaMobyCreateFunc_Metropolis(int oclass, int bytes)
{
    u8 *obj;

    for (obj = D_002485E0; obj < D_002485E4; obj += 256) {
        if (obj[32] >= 254 && D_002412AC >= *(unsigned int *)(obj + 160)) {
            void *vars = 0;

            if (bytes)
                vars = mobyAllocPVars_Metropolis(bytes);
            if (!vars && bytes)
                goto fail;

            if (obj[32] == 255)
                obj[288] = 255;
            mobyInitFromOClass_Metropolis(obj, oclass);
            *(void **)(obj + 104) = vars;
            if (bytes)
                memFill32_Metropolis(vars, 0, bytes);
            if (D_00248500)
                D_00248500--;
            return obj;
        }
    }

fail:
    if (D_001D7AC0)
        mobyGetLastDynamicClassRecord_Metropolis();
    return 0;
}
