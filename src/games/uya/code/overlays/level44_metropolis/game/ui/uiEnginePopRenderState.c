extern int D_002493DC;
extern void vaFontSet_Metropolis(int);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern float D_00259A30[];
void uiEnginePopRenderState_Metropolis(void)
{
    vaFontSet_Metropolis(D_002493DC);
    D_00259A30[0] = *(float *)0x2493d8;
    renderRefreshProjectionScalars_Metropolis();
}
