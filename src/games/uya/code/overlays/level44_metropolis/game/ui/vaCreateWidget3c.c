/* shelf-compile-profile: opt_stack_nosplit */
extern int uiEnsureWidget3c_Metropolis(void);
extern int vaWidgetSetPosition_Metropolis(void *a0, float f12, float f13);
extern int vaWidgetSetColor_Metropolis(void *a0, void *a1);
extern int vaWidgetSetScale_Metropolis(void *a0, float f14, float f15);
extern int vaWidgetSetFrameId_Metropolis(void *a0, float f16, float f17);

int vaCreateWidget3c_Metropolis(void *a0, void *a1, float f12, float f13, float f14, float f15, float f16, float f17) {
    int s2 = uiEnsureWidget3c_Metropolis();
    int r0 = vaWidgetSetPosition_Metropolis(a0, f12, f13) != 0;
    int r1, r2, r3;
    if (s2 == 0) r0 = 0;
    r1 = vaWidgetSetColor_Metropolis(a0, a1) != 0;
    r0 = r0 & r1;
    r2 = vaWidgetSetScale_Metropolis(a0, f14, f15) != 0;
    r0 = r0 & r2;
    r3 = vaWidgetSetFrameId_Metropolis(a0, f16, f17) != 0;
    return r0 & r3;
}
