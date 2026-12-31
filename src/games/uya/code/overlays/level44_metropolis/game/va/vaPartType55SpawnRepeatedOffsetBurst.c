// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_quadword.h"

extern unsigned char *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_0029312C[];
extern void vaPartType58UpdateAlphaScaleFall_Metropolis(unsigned char *part);

unsigned char *vaPartType55SpawnRepeatedOffsetBurst_Metropolis(
    const float *position, const float *velocity, int ticksArg, unsigned color,
    int mode, int alpha, int endAlpha, int weight, float size, float endSize, float gravity)
{
    register int ticks __asm__("$19") = ticksArg;
    unsigned char *part = vaAllocPart_Metropolis(0x55);

    if (part) {
        unsigned char *state;
        float fade;

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        *(float *)(part + 28) = weight;
        *(unsigned *)(part + 4) = ((unsigned)alpha << 24) | color;
        part[9] = 68;
        part[3] = 72;
        part[1] = 0;
        *(float *)(part + 12) = size;
        part[8] = randomIntMod_Metropolis(255);

        state = part + 32;
        part[2] = D_0029312C[0][0];
        *(float *)state = velocity[0];
        *(float *)(state + 4) = velocity[1];
        *(float *)(state + 8) = velocity[2];
        *(float *)(state + 12) = gravity;
        state[21] = mode;

        fade = (float)(endAlpha - alpha) / ticks * 0.05f;
        if (fade > 1.0f)
            fade = 1.0f;
        *(float *)(state + 24) = alpha;
        *(short *)(state + 22) = (int)(fade * 32767.0f);
        *(float *)(state + 16) = (endSize - size) / ticks;

        /* Use the signed EE magnitude for lifetime only. The rates retain the sign.
         * Keep the full s3 save and store its low half without a narrowing mask.
         * As in signedMagnitude, neg traps for INT_MIN. */
        {
            register UyaQuadword duration __asm__("$19");

            __asm__ (".set noreorder\n\tblezl %0,1f\n\tneg %0,%0\n1:\n\t.set reorder"
                     : "=r"(duration) : "0"(ticks));
            __asm__ ("sh %1,%0" : "=m"(*(short *)(part + 10)) : "r"(duration));
        }
        *(void (**)(unsigned char *))(state + 28) = vaPartType58UpdateAlphaScaleFall_Metropolis;
    }
    return part;
}
