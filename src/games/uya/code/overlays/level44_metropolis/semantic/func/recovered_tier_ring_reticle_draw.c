/* Recovered direct-call concentric-ring reticle draw (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void  vaVU0_addGSRegister_Metropolis(int reg, unsigned long long value); /* 0x4c1548 */
extern int   vaGetEffectTex_Metropolis(void *key);                              /* 0x44afb8 */
extern void  vaDrawStripInit_Metropolis(void *a);                               /* 0x44e008 */
extern void  vaFastDrawStrip_Metropolis(int count, const void *verts, const void *colours,
                                        const void *depths, int flags);         /* 0x44f48c */
extern void  vecTransformByMatrix4_Metropolis(float *out, const float *in, const void *matrix);
                                                                                /* 0x4523a8 */
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b, float t);
                                                                                /* 0x453028 */
extern float vaFastSinf_Metropolis(float x);                                    /* 0x4524c0 */
extern float vaFastCosf_Metropolis(float x);                                    /* 0x4524a8 */

extern float g_ringUnitX[];      /* 0x242920, gp-22560 */
extern float g_ringUnitY[];      /* 0x242930, gp-22512 */
extern int   g_ringModeFlag;     /* 0x246930, gp-9232; also read absolutely from 0x245d30 */

extern float        g_ringVerts[];    /* 0x265480 */
extern unsigned int g_ringColours[];  /* 0x265588 */
extern float        g_ringDepths[];   /* 0x2655e0 */

#define RING_SLOTS   22
#define RING_EMITTED 11
#define TENTH_PI     0.31415927f   /* 0x3ea0d97c */

/* metropolisRecoveredDirectCall_00450b28  1184 bytes / 296 instructions
 * proposed : drawConcentricRingReticle  == metropolisRecoveredDirectCall_00450b28 0x450b28
 * evidence : callers `gatlingTurretUpdateTargetingVisuals` and `swingshotOrbDrawCallback`; it sets
 *            GS state, seeds a 22-slot vertex buffer, and emits up to ten 22-vertex strips.
 * contract : (const void *matrix, void *texKey, unsigned int colour, int count, int mode,
 *             float phase) -> void
 * confidence: medium
 *            uses are `lui $1` constant materialisation)
 * matchable: yes -- no hand-written tells (scanned: no MMI, no trapping arithmetic, all 11 `$at`
 *            uses are `lui $1` constant materialisation)
 * risks    : `0x242920`/`0x242930` are unnamed unit-circle tables; the GS register values are
 *            transcribed, not decoded
 *
 * ## THE OUTER LOOP IS 2x UNROLLED, AND THE BACK-EDGE RE-ENTERS *INSIDE* THE FIRST COPY
 *
 * Two near-identical ring emitters sit at `0x450d78` and `0x450e84`. The loop closes with
 *
 *     bnezl $16,0x450d88
 *       add.s $f22,$f22,$f26      ; angle += pi/10, in the annulled slot
 *
 * -- jumping to `0x450d88`, which is **four instructions past the head of the first emitter**.
 * The skipped prologue (`$f25 = 1.0f` and the first `add.s`) runs only on entry, and the annulled
 * slot supplies the increment the re-entry point would otherwise miss.
 *
 * So this is one loop emitting **two rings per iteration**, not two sequential passes. A
 * reconstruction written as a single `for` body is semantically right and structurally unrelated;
 * one written as two sequential loops is simply wrong. The count is decremented and tested
 * *between* the two halves as well (`beqz $16,0x450f7c` at `0x450e7c`), so an odd count exits
 * mid-iteration.
 *
 * The two copies are **not** register-identical: the first uses `$21`/`$20` for the two unit
 * tables and `$18`/`$19`/`$16` for the outputs, the second `$20`/`$19` and `$21`/`$16`. Copying
 * one body into the other is the mistake this function is shaped to punish.
 *
 * ## THE INNER LOOP WRITES EVERY OTHER SLOT OF A 22-SLOT BUFFER
 *
 * A 22-iteration setup loop earlier in the function fills all 22 slots of three parallel arrays at
 * strides 12 / 4 / 8, but stores a vertex only on **even** indices (`(i ^ 1) & 1`). The emitters
 * then walk 11 iterations at strides 24 / 8 / 16 -- exactly double -- so they rewrite precisely
 * the even slots the setup seeded.
 *
 * The inner counter runs `20, 18, ... 0` with `bgez`, giving 11 passes. Reading it as a count of
 * 20 or 22 overruns.
 *
 * ## Per-ring state advances by three independent steps
 *
 *     angle += 0.31415927f;              /- pi/10 -- one tenth of a turn per ring -/
 *     t     += (count < 0) ? 0.0f : 1.0f / count;
 *     depth -= 1.0f;
 *
 * `t` feeds `vaColorLerpFunc`, so the rings fade from one colour to the other across the stack;
 * `depth` steps the strip back one unit per ring. A **negative** count sets the `t` step to zero
 * (the reciprocal is skipped entirely and `count` is negated for the clamp), so a negative count
 * draws `|count|` rings all in the start colour.
 *
 * The count is clamped to ten with `movn` after the sign handling, so at most ten rings are ever
 * drawn regardless of the argument.
 *
 * ## The mode argument selects GS state, and mode 2 latches a global
 *
 *     mode 0 -> reg 71 = 0x513f1,  reg 66 = 0x8000000000000044
 *     mode 2 -> reg 71 = 0x513f1,  g_ringModeFlag |= 1,  reg 66 = 0x8000000000000048
 *     other  -> reg 71 = 0x53001,  reg 66 = 0x8000000000000048
 *
 * Modes 0 and 2 share a `reg 71` value and differ only in the flag and the low byte of `reg 66`.
 * The flag is **read absolutely** from `0x245d30` and **written gp-relative** to `0x246930` --
 * two different addresses, so this is not a read-modify-write of one global but a copy from one to
 * another with a bit set. Recorded as observed; I have not chased which is authoritative.
 *
 * `0x8000000000000044` is the same constant `renderPreviewSetupTextureWindowAndGs` (batch 25)
 * uses, built the same `dli`/`dsll`/`ori` way.
 *
 * ## `frac(phase) + 7.0f`
 *
 * The float argument is truncated, converted back, and subtracted from itself to isolate the
 * fractional part, then offset by 7.0f. That value becomes the per-ring depth seed, decremented by
 * 1.0 per ring -- so ten rings span depths 7+frac down to -2+frac.
 */
void drawConcentricRingReticle_Metropolis(const void *matrix, void *texKey, unsigned int colour,
                                          int count, int mode, float phase)
{
    float scratch[8];
    unsigned int maskedColour = colour & 0x00FFFFFF;
    float angle = 0.0f;
    float t = 0.0f;
    float depth;
    float step;
    int rings;
    int i;
    int k;

    vaVU0_addGSRegister_Metropolis(8, 0);
    vaVU0_addGSRegister_Metropolis(20, 0xFF9000000260ULL);
    vaVU0_addGSRegister_Metropolis(6, vaGetEffectTex_Metropolis(texKey));

    if (mode == 0) {
        vaVU0_addGSRegister_Metropolis(71, 0x513F1);
        vaVU0_addGSRegister_Metropolis(66, 0x8000000000000044ULL);
    } else if (mode == 2) {
        vaVU0_addGSRegister_Metropolis(71, 0x513F1);
        g_ringModeFlag |= 1;
        vaVU0_addGSRegister_Metropolis(66, 0x8000000000000048ULL);
    } else {
        vaVU0_addGSRegister_Metropolis(71, 0x53001);
        vaVU0_addGSRegister_Metropolis(66, 0x8000000000000048ULL);
    }

    vaDrawStripInit_Metropolis(0);

    depth = (phase - (float)(int)phase) + 7.0f;

    /* Seed all 22 slots; only even indices receive a vertex. */
    scratch[0] = 0.0f;
    scratch[1] = 0.0f;
    scratch[2] = 1.0f;
    scratch[3] = 1.0f;
    vecTransformByMatrix4_Metropolis(&scratch[4], &scratch[0], matrix);
    for (i = 0; i < RING_SLOTS; i++) {
        g_ringDepths[i * 2] = (float)((i / 2) & 1);
        if (((i ^ 1) & 1) != 0) {
            g_ringVerts[i * 3 + 0] = scratch[4];
            g_ringVerts[i * 3 + 1] = scratch[5];
            g_ringVerts[i * 3 + 2] = scratch[6];
            g_ringColours[i] = maskedColour;
            g_ringDepths[i * 2 + 1] = depth;
        }
    }

    if (count < 0) {
        step = 0.0f;
        count = -count;
    } else {
        step = 1.0f / (float)count;
    }
    rings = (count < 11) ? count : 10;

    while (rings != 0) {
        float s;
        unsigned int ringColour;

        angle += TENTH_PI;
        t += step;
        depth -= 1.0f;
        s = vaFastSinf_Metropolis(angle);
        scratch[2] = vaFastCosf_Metropolis(angle);
        ringColour = vaColorLerpFunc_Metropolis(colour, maskedColour, t);

        for (k = 0; k < RING_EMITTED; k++) {
            scratch[0] = s * g_ringUnitX[k];
            scratch[1] = s * g_ringUnitY[k];
            vecTransformByMatrix4_Metropolis(&scratch[4], &scratch[0], matrix);
            g_ringVerts[k * 6 + 0] = scratch[4];
            g_ringVerts[k * 6 + 1] = scratch[5];
            g_ringVerts[k * 6 + 2] = scratch[6];
            g_ringColours[k * 2] = ringColour;
            g_ringDepths[k * 4] = depth;
        }

        vaFastDrawStrip_Metropolis(RING_SLOTS, g_ringVerts, g_ringColours, g_ringDepths, 1);
        rings--;
    }
}
