// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DBF54 D_001DBF58 D_001DBF5C D_001DBF60
struct Moby { char pad[0xF8]; float yaw; };
struct PVar { char pad0[0x80]; char t0[0x68]; float fE8; char pad1[0x14]; char t1[0x60]; float f160; char pad2[0x1C]; char t2[0x60]; float f1E0; char pad3[0x2C]; float f210; float f214; };
extern float D_001DBF54, D_001DBF58, D_001DBF5C, D_001DBF60;
extern float angleSubWrapPi_Metropolis(float, float);
extern void mobyUpdateManipulatorTween_Metropolis(struct Moby *, char *, int, float, float);

void turretUpdateManipulatorTweens_Metropolis(struct Moby *moby, struct PVar *pvar)
{
    pvar->fE8 = angleSubWrapPi_Metropolis(pvar->f210, moby->yaw);
    mobyUpdateManipulatorTween_Metropolis(moby, pvar->t0, 0, D_001DBF54, D_001DBF58);
    pvar->f160 = pvar->f214;
    mobyUpdateManipulatorTween_Metropolis(moby, pvar->t1, 2, D_001DBF5C, D_001DBF60);
    pvar->f1E0 = pvar->f214 * 0.35f;
    mobyUpdateManipulatorTween_Metropolis(moby, pvar->t2, 3, D_001DBF5C, D_001DBF60);
}
