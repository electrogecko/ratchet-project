// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC2C4 D_001DC2C8 D_001DC2CC D_001DC2D0 D_001DC2D4 D_001DC2D8 D_001DC2DC D_001DC2E0 D_001DC2E4 D_001DC2E8 D_001DC2EC D_001DC2F0

typedef unsigned char u8;

extern float D_001DC2C4, D_001DC2D0, D_001DC2D4, D_001DC2D8, D_001DC2DC, D_001DC2E8, D_001DC2EC;
extern int D_001DC2C8, D_001DC2CC, D_001DC2E0, D_001DC2E4, D_001DC2F0;
extern u8 *D_00292FD8[];
extern void randomScatterVectorWide_Metropolis(float *, float, float);
/* Preserve the EE argument order at this call site. */
extern void emitDebris(const float *, float *, float, float, int, float, int, int, int, int, int)
    __asm__("weaponImpactBurstEmitDebrisSpray_Metropolis");
extern int randomIntMod_Metropolis(int);
extern void sharedEffectBurstCreate_Metropolis(const float *, int, int, int, int, int, int, int,
    float, float, float, float, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern u8 *vaPartType7fSpawnColorMoveFall_Metropolis(const float *, float *, int, int, int, int, float, float, float, int);
extern void vecScale_Metropolis(float *, float *, float);

void teamDamageObjectiveEmitDebrisParticleSet_Metropolis(float size, const float *pos, int count, int range, int chance)
{
    float dir[4] __attribute__((aligned(16)));
    int i;

    randomScatterVectorWide_Metropolis(dir, D_001DC2C4 * 0.5f * (1.f/60), D_001DC2C4 * (1.f/60));
    emitDebris(pos, dir, -100000.f, size * D_001DC2D0, D_001DC2CC,
               -5.f, 7, 5, D_001DC2C8, range, 0);

    if (chance > 0 && !randomIntMod_Metropolis(chance))
        sharedEffectBurstCreate_Metropolis(
            pos, 0, 2, 2, 2, 1, 2, 1, size * 0.6f, 0.f, 0.f, 0.f,
            0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388ef7, 0x63f7, 0x407fff, 0x20ff,
            0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0);

    for (i = 0; i < count; ++i) {
        u8 *part;

        randomScatterVectorWide_Metropolis(dir, D_001DC2D4 * 0.5f * (1.f/60), D_001DC2D4 * (1.f/60));

        part = vaPartType7fSpawnColorMoveFall_Metropolis(
            pos, dir, D_001DC2E0, randomIntRangeInclusive_Metropolis(-2, 2),
            0x7f407fff, 0x407fff,
            D_001DC2DC * size * 210000.f, D_001DC2DC * size * 210000.f,
            randomFloatRange_Metropolis(D_001DC2E8 * 0.6f, D_001DC2E8), 0);
        if (part) {
            part[9] = 242;
            part[3] = randomIntMod_Metropolis(D_001DC2F0) ? 68 : 72;
            part[2] = D_00292FD8[97][3];
        }

        if (randomIntMod_Metropolis(4)) {
            vecScale_Metropolis(dir, dir, D_001DC2D8);
            __asm__ ("abs.s %0,%1" : "=f"(dir[2]) : "f"(dir[2]));

            part = vaPartType7fSpawnColorMoveFall_Metropolis(
                pos, dir, D_001DC2E4, randomIntRangeInclusive_Metropolis(-2, 2),
                0x7f0048ff, 0x48ff,
                D_001DC2DC * size * 0.3f * 210000.f, D_001DC2DC * size * 0.04f * 210000.f,
                randomFloatRange_Metropolis(D_001DC2EC * 0.6f, D_001DC2EC), 0);
            if (part) {
                part[9] = 242;
                part[3] = randomIntMod_Metropolis(D_001DC2F0) ? 68 : 72;
                part[2] = D_00292FD8[97][3];
            }
        }
    }
}
