// shelf-compile-profile: g8_opt_stack_eeas_loop6_g1
// shelf-hoist-only: D_001DC008 D_001DC00C D_001DE06C

#include "metropolis_quadword.h"
#include "metropolis_magnitude.h"

typedef unsigned char u8;
typedef union { float f[4]; UyaQuadword q; } Vector;

typedef struct {
    char pad[16];
    Vector pos;
    char gap[20];
    unsigned short flags;
    char gap2[96];
    int field;
    char gap3[14];
    short type;
    char gap4[16];
    u8 timer;
} Moby;

extern int D_002412AC, D_002498F8, D_002498FC, D_00248500;
extern int D_001DE06C, D_001DC008, D_001DC00C;
extern int vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern void soundMarkHandleFlag40_Metropolis(int, Vector *);
extern void vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(Vector *, int, unsigned, float, float, float, float, float);
extern void func_00477D88(int *, int, int);
/* EE assigns the eight floats separately from the integer arguments. */
extern void emitPickupBurst(Moby *, int, Vector *, float, float, float, float, int, float, float,
    int, int, int, int, int, int, float, float) __asm__("effectEmitImpactBurst_Metropolis");
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);

void weaponPickupPlayHitFeedback_Metropolis(Moby *obj, int unused, Moby *source)
{
    Vector pos, dir, zero;
    int i, elapsed, count, mask, budget;

    if (signedMagnitude(D_002412AC - D_002498F8) >= 2) {
        int handle = vaSoundMobyPlayFunc_Metropolis(0, 0, obj);
        UyaQuadword q = 0;

        dir.q = q;
        dir.f[2] = .5f;
        soundMarkHandleFlag40_Metropolis(handle, &dir);
        {
            register int now __asm__("$3") = D_002412AC;
            __asm__ ("" : "+r"(now));
            D_002498F8 = now;
        }
    }

    /* The GP store to D_001DE06C addresses the same runtime word as D_002498FC. */
    if (signedMagnitude(D_002412AC - D_002498FC) >= 2)
        D_001DE06C = D_002412AC;

    pos.q = obj->pos.q;
    pos.f[2] += .3f;
    vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(&pos, 1, 0x40808080, .3f, 1.01f, 1.075f, .05f, 50000.f);
    for (i = 4; i >= 0; i--)
        vaPartType0dSpawnTwoPhaseAlphaScale_Metropolis(&pos, 1, 0x40808080, .3f, 1.01f, 1.07f, .05f, 50000.f);

    /* Retail prepares this vector despite passing a separate zero offset below. */
    if (source)
        dir.q = source->pos.q;
    else {
        clearQuadword(&dir);
        dir.f[2] = 1.f;
    }

    elapsed = signedMagnitude(D_002412AC - D_001DC008);
    if (elapsed > 240) {
        D_001DC008 = D_002412AC;
        D_001DC00C = 0;
    } else if (D_002412AC != D_001DC008) {
        func_00477D88(&D_001DC00C, 0, elapsed >> 2);
        D_001DC008 = D_002412AC;
    }

    {
        register int initial __asm__("$2") = D_00248500;
        budget = initial;
        __asm__ ("" : "+r"(initial));
        if (initial > 250 && D_001DC00C < 5)
            count = 4;
        else if (budget > 200 && D_001DC00C < 10)
            count = 3;
        else if (budget > 150 && D_001DC00C < 15)
            count = 2;
        else if (budget > 100 && D_001DC00C < 20)
            count = 1;
        else
            count = 0;
    }

    if (count) {
        D_001DC00C += count;
        mask = 0;
        switch (obj->type) {
        case 511:
        case 6842: case 6843: case 6844: case 6845:
        case 6846: case 6847: case 6848: case 6849:
        case 6898: case 6921: case 6922: case 6923: case 6987:
            switch (count) {
            case 1: mask = 1; break;
            case 2: mask = 5; break;
            case 3: case 4:
            default: mask = 37; break;
            }
            break;
        case 501: case 512:
            mask = (1 << (count - 1)) - 1;
            if (mask > 15)
                mask = 15;
            break;
        }

        if (mask) {
            clearQuadword(&zero);
            emitPickupBurst(obj, mask, &zero, 3.f, 6.f, 3.f, 6.f,
                255, -1.f, -1.f, 180, 0, 0, 35, 0, 3, 1.f, 1.f);
        }
    }

    obj->flags |= 1;
    mobySetStateAndRememberPrevious_Metropolis(obj, 3, -1);
    obj->field = 0;
    obj->timer = 15;
}
