// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001DB25C

extern float D_001DB25C;
extern float D_249770[4];
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern void effectOClass18dfDrawLinkedVisualRecords_Metropolis(void *);
extern void vaDrawBillboardQuad_Metropolis(float *, int, int, int, float, float, float);

void effectOClass18dfDrawCallback_Metropolis(void *owner)
{
    float phase, outer, inner, glow;
    int c1, c2, c3;

    D_001DB25C = angleAddWrapPi_Metropolis(D_001DB25C, 0.125f);
    phase = (vaFastCosf_Metropolis(D_001DB25C) + 1.0f) * 0.5f;
    inner = phase * 0.0625f + 0.0625f;
    glow = phase * (0.35f - 0.15f) + 0.15f;
    outer = phase * 0.125f + 0.125f;

    c1 = vaColorLerpFunc_Metropolis(0x2f007f00, 0x3f007f00, phase);
    c2 = vaColorLerpFunc_Metropolis(0x2f7f7f7f, 0x5f7f7f7f, phase);
    c3 = vaColorLerpFunc_Metropolis(0x10208040, 0x10208040, phase);

    effectOClass18dfDrawLinkedVisualRecords_Metropolis(owner);
    vaDrawBillboardQuad_Metropolis(D_249770, 49, c1, 1, outer, 0.125f, 0.0f);
    vaDrawBillboardQuad_Metropolis(D_249770, 49, c2, 1, inner, 0.124f, 0.0f);
    vaDrawBillboardQuad_Metropolis(D_249770, 11, c3, 1, glow, 0.123f, 0.0f);
}
