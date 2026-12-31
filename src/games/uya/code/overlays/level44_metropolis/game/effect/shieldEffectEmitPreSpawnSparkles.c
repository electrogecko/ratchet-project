// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC148 D_001DC14C

typedef unsigned char u8;
extern int D_0024145C;
extern int D_001DC148, D_001DC14C;
extern u8 *D_0029315C[];
extern void randomScatterVectorSmall_Metropolis(float *, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern u8 *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(float *, float *, int, unsigned, int, int, int, int, float, float, float);

void shieldEffectEmitPreSpawnSparkles_Metropolis(float *pos)
{
    float velocity[4] __attribute__((aligned(16)));
    int i;

    for (i = 0; i < 2; ++i) {
        int color, life;
        float scaled;
        float size, z;
        u8 *part;

        randomScatterVectorSmall_Metropolis(velocity, 0.06666667f, 0.09166667f);
        z = velocity[2];
        /* Keep the lower bound live across the EE absolute value operation. */
        __asm__ volatile ("abs.s %0,%0" : "+f"(z) : "f"(2.0f));
        velocity[2] = z + randomFloatRange_Metropolis(2.0f, 3.5f) * 0.0166666675f;
        size = randomFloatRange_Metropolis(0.06f, 0.22f);
        color = randomIntMod_Metropolis(3) ? D_001DC14C : D_001DC148;

        switch (D_0024145C) {
        case 41:
        case 45:
        case 47:
            color = randomIntMod_Metropolis(3) ? 0x605129 : 0x5a523e;
            break;
        case 12:
        case 18:
        case 40:
        case 42:
        case 43:
        case 44:
            color = randomIntMod_Metropolis(3) ? 0x263438 : 0x273538;
            break;
        }

        life = randomIntRangeInclusive_Metropolis(90, 150);
        scaled = size * 210000.0f;
        part = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(pos, velocity, life, color,
            -2, 127, 127, 0, scaled, scaled, 0.00433333358f);
        if (part) {
            part[2] = D_0029315C[0][randomIntMod_Metropolis(3) + 10];
            part[3] = 68;
        }
    }
}
