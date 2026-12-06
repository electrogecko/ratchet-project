/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern void *vaGuberGetObjectByMoby_Metropolis(void *);
extern u8 *vaMobyGetDamageFunc_Metropolis(void *, s32, s32);
extern void mobyEffectQueryStateValue_Metropolis(void *, void *);
extern u8 *vaGetDamager_Metropolis(s32);
extern void vaSoundMobyPlayFunc_Metropolis(s32, s32, void *);
extern void mobyStartColorPulse_Metropolis(void *, void *);

void teamDamageObjectiveApplyLocalDamageFeedback_Metropolis(u8 *arg0) {
    u8 *v0 = (u8 *)vaGuberGetObjectByMoby_Metropolis(arg0);
    u8 *s2 = *(u8 **)(arg0 + 0x68);

    if (v0 != 0 && *(s32 *)(v0 + 4) != *(s32 *)0x249A74) {
        u8 *v0_2 = vaMobyGetDamageFunc_Metropolis(arg0, 0x10000, 0);
        mobyEffectQueryStateValue_Metropolis(arg0, v0_2);
        if (v0_2 != 0 && *(s32 *)(v0_2 + 0x20) != 0) {
            u8 *v0_3 = vaGetDamager_Metropolis(*(s32 *)(v0_2 + 0x20));
            s32 v1 = 1;
            if (v0_3 != 0) {
                s32 (**vtbl)(void *, s32) = *(s32 (***)(void *, s32))(v0_3 + 0x14);
                v1 = (vtbl[7](v0_3, *(s32 *)(s2 + 0x88)) ^ 1) & 0xFF;
            }
            if (v1 != 0) {
                vaSoundMobyPlayFunc_Metropolis(2, 0, arg0);
                mobyStartColorPulse_Metropolis(arg0, s2 + 0x70);
            }
        }
        arg0[0xA8] = 0xFF;
    }
}
