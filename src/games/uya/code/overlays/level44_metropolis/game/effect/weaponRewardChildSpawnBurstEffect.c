// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC120

typedef unsigned char u8;
extern float D_001DC120;
extern void sharedEffectBurstCreate_Metropolis(
            float *, int, int, int, int, int, int, int,
            int, int, int, int, int, int, int, int,
            int, int, int, int, int, int,
            int, int, int, int,
            float, float, float, float);

void weaponRewardChildSpawnBurstEffect_Metropolis(u8 *obj, float *pos)
{
    u8 *p = *(u8 **)(obj + 104);

    if (*(float *)(p + 44) > 0.0f)
        sharedEffectBurstCreate_Metropolis(
            pos, 0, 0, 20, 20, 10, 45, 0,
            0, 0, 0, 0, 1, 0, 0x1010000, 0,
            0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
            0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
            D_001DC120, 0.0f, (float)*(int *)(p + 24), *(float *)(p + 44));
    else
        sharedEffectBurstCreate_Metropolis(
            pos, 0, 0, 20, 20, 10, 45, 0,
            0, 0, 0, 0, 1, 0, 0x1010000, 0,
            0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
            0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
            D_001DC120, 0.0f, 0.0f, 2.0f);
}
