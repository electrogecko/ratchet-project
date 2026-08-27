/* Recovered GUI animation GS packet emitter (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define R_QUADCOUNT  0x02   /* signed halfword */
#define R_VERTCOUNT  0x00
#define R_TEXCOUNT   0x06
#define R_FRAMECOUNT 0x08
#define R_VERTS      0x10
#define R_TEXDESC    0x18   /* 16 bytes per texture */
#define R_TEXDATA    0x1c
#define R_QUADS      0x14   /* 4 bytes per quad */
#define R_ALTFLAG    0x24
#define R_ALTARG     0x28

#define SPR_VERTS  0x70000000
#define SPR_POSES  0x70002000
#define SPR_STATE  0x70001fc0

extern unsigned char g_guiWideScaleFlag;   /* 0x245240 -- gp-12032 */
extern unsigned int g_guiTexVramCursor;    /* 0x240470 */
extern int g_guiTexSlotCount;              /* 0x24817c */
extern unsigned char *g_guiTexSlotTable;   /* 0x259c40 */
extern int g_screenWidth;                  /* 0x240480 */
extern int g_screenHeight;                 /* 0x240484 */
extern int g_hudOriginX;                   /* 0x240490 */
extern int g_hudOriginY;                   /* 0x240494 */
extern float g_renderProjectionScalarX;    /* 0x259a30 */
extern float g_renderProjectionScalarY;    /* 0x259a34 */
extern float g_guiBaseScaleX;              /* 0x245250 -- gp-12016 */
extern float g_guiBaseScaleY;              /* 0x245274 */
extern unsigned char g_guiHalfHeightFlag[];/* 0x1a5990 + 173 */
extern unsigned char g_guiQuadTemplate[];  /* 0x245200 -- gp-12096, 16 bytes */
extern unsigned char *g_hudDmaChainCursor; /* 0x249150 -- gp+4112 */

extern void guiEmitDrawGifStatePacket_Metropolis(void);                   /* 0x4c4668 */
extern void guiScaleMatrix_0x451f48(void *dst, void *src, float s);
extern void guiConcatMatrix_0x452a90(void *dst, const void *a, const void *b);
extern void guiBuildDrawStateOnStack(void *scratch);                      /* 0x4526b0 */
extern void guiBuildAnimPoseMatrices_Metropolis(void *res, void *out, float frame);
extern void guiTransformVerts_0x469ae8(void *verts, void *m, int count,
                                       unsigned int packed);
extern void guiTransformVertsAlt_0x469c28(void *verts, void *m, int count, int arg,
                                          unsigned int packed);

/* guiEmitAnimDrawPackets_Metropolis  0x4c4ab8  1344 bytes / 336 instructions
 * name     : TSV name retained.
 * contract : (void *resource, unsigned int packed, void *scratch, float x, float y,
 *             float frame) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- `lq` / `sq`
 * risks    : the 64-bit texture-register assembly is transcribed shift by shift; the
 *            GS field meanings are **not** decoded and the names below say so. Six
 *            callees in the `0x45`/`0x46` ranges are outside this task's scope.
 *
 * ## THE `lq`/`sq` IS A 16-BYTE TEMPLATE COPY, THE THIRD DISTINCT USE IN THIS CLUSTER
 *
 *     lq $3,0($13)             ; $13 = gp-12096 = 0x245200
 *     sq $3,16($4)
 *
 * A fixed GIF tag copied verbatim into every quad packet -- like
 * `hudTextureDrawFrameQuadColored` (batch 24), and unlike
 * `guiRenderHudPromptTextLayout` (batch 38) where the same instruction pair is the
 * register save convention. Three functions, three reasons, one tell.
 *
 * ## THE TEXTURE REGISTER IS BUILT FROM SEVEN OR-ED FIELDS, TWO OF THEM 64-BIT
 *
 *     dsll32 $3,$3,0x10 / dsra $3,$3,0x16      ; (u16 << 48) >> 22
 *     dsll32 $6,$6,0x10 / dsra $6,$6,0x12      ; (u16 << 48) >> 18
 *     dsll32 $3,$11,0x5                        ; cursor>>8, << 37
 *     addiu $15,$0,-1 / dsll32 $15,$15,0x1f    ; the sign bit, 1 << 63
 *
 * `dsll32` adds 32 to its shift amount, so `dsll32 …,0x10` is 48 and `dsll32 …,0x1f`
 * is 63. Reading either as its literal operand puts every field in the wrong place --
 * the same trap as `0xe800 << 47` in batch 24.
 *
 * `$25 = 0x1300000` and `$24 = 0x8000 << 19 = 0x400000000` are both built once above
 * the loop and ORed in unchanged on every iteration.
 *
 * ## `movz` CLAMPS A SHIFT AMOUNT TO ZERO, AND A NEGATIVE ONE WOULD BE MASKED ANYWAY
 *
 *     addiu $2,$5,-6 / slt $4,$21,$2           ; $21 = -1, so: -1 < (w - 6)
 *     movz  $2,$0,$4                           ; WRITES WHEN THAT IS FALSE
 *     sllv  $2,$13,$2
 *
 * A texture whose `+0x0c` halfword is below 6 gets a shift of 0 rather than a negative
 * one. `sllv` masks to 31 regardless, so the clamp changes the *value*, not the safety.
 *
 * ## THE SLOT TABLE IS BOUNDED AT 64 AND THE VRAM CURSOR IS NOT
 *
 *     slti $3,$9,64 / beqz $3,skip
 *
 * Registration into `0x259c40` stops at 64 entries, but `0x240470` is advanced by
 * `1 << (w + h)` **before** that test and stored unconditionally. So past 64 textures
 * the cursor keeps moving while nothing records where.
 *
 * ## THE WIDE-SCALE CORRECTION IS APPLIED HERE, IN PLACE, ON THE CALLER'S SCRATCH
 *
 *     lbu   $2,-12032($28)
 *     beqz  $2,skip
 *     mul.s $f0,$f0,$f2        ; 1.1800001f -> scratch[0]
 *     mul.s $f1,$f1,$f3        ; 1.1259999f -> scratch[40]
 *
 * The same pair `guiMeasureAnimBounds` uses (batch 30), and the reason
 * `guiDrawHudBracketCorners` clears the flag around its six draws (batch 35) while
 * `guiPlayerHudBundleRenderMissionDef` sets it (batch 39). Three functions'
 * behaviour resolves here.
 *
 * The write is to `scratch[0]` and `scratch[40]` -- the caller's buffer, the same two
 * slots `guiDrawAnimAtFrame` wrote the scaled values into (batch 14). So the
 * correction compounds onto values the caller already computed.
 *
 * ## THE BASE MATRIX DIVIDES BY THE PROJECTION SCALARS AND NEGATES Y
 *
 * `(screenW/2) / 0x259a30` and `-((screenH/2) / 0x259a34)`, written to two separate
 * globals (`0x245250` `$gp`-relative, `0x245274` absolute) rather than to a local --
 * so they persist after the call. A byte at `0x1a5990 + 173` then multiplies the Y
 * term by `0.75000006f` in place.
 *
 * `sra $3,$3,0x1` halves the screen dimensions, rounding toward negative infinity --
 * the same plain-`sra` form batch 38 uses and *not* the `(x + (x>>>31)) >> 1` idiom
 * batch 36 uses on the same globals.
 *
 * ## THE QUAD LOOP HAS A TEXTURE-SWITCH ENTRY THAT CONSUMES A SLOT WITHOUT EMITTING
 *
 *     lw   $2,0($6) / sra $2,$2,0x8
 *     bne  $2,$14,emit         ; $14 = -1
 *     ... pick a new $11 from the texture table, or rebuild the default ...
 *     beqz $0,loop_tail
 *     addiu $7,$7,-1           ; delay slot: decrement
 *   loop_tail: addiu $7,$7,1   ; and immediately increment
 *
 * `$7` is decremented and re-incremented, so the entry advances `$6` by 4 without
 * costing an iteration -- a switch record inline in the quad stream. The default
 * 64-bit word is **rebuilt from scratch** in that arm rather than kept, five
 * instructions duplicated from the prologue.
 *
 * ## THE FOUR VERTICES ARE READ IN THE ORDER 0, 1, 3, 2
 *
 *     lbu $2,0($6) ... lbu $2,1($6) ... lbu $2,3($6) ... lbu $2,2($6)
 *
 * A quad winding, not an array walk. Each index is `<< 5` into scratchpad at
 * `0x70000000` and three doublewords are copied per vertex. Writing the loop in index
 * order transposes two corners of every quad.
 *
 * ## objdump ELIDES FOUR `nop`s
 *
 * 332 listed against `1344 / 4 = 336`, at the two `div.s` sites. One of the nine
 * functions the pre-batch triage flagged.
 */
void guiEmitAnimDrawPackets_Metropolis(void *resource, unsigned int packed,
                                       void *scratch, float x, float y, float frame)
{
    char *r = (char *)resource;
    char *s = (char *)scratch;
    unsigned char state[64];
    unsigned long long texWord;
    int i;

    if ((int)packed >> 24 == 0) {
        return;
    }

    for (i = 0; i < *(short *)(r + R_TEXCOUNT); i++) {
        unsigned char *d = *(unsigned char **)(r + R_TEXDESC) + i * 16;
        unsigned int cursor = g_guiTexVramCursor;
        int slot = g_guiTexSlotCount;
        int w = *(short *)(d + 12);
        int h = *(short *)(d + 14);
        int shift = (w - 6 > -1) ? (w - 6) : 0;          /* movz */
        unsigned long long reg;

        reg = (unsigned long long)(cursor + 1024 >> 8)
            | ((unsigned long long)(1 << shift) << 14)
            | ((((unsigned long long)*(unsigned short *)(d + 12)) << 48 >> 22)
               | 0x1300000ull)
            | (((unsigned long long)*(unsigned short *)(d + 14)) << 48 >> 18)
            | ((unsigned long long)(cursor >> 8) << 37)
            | 0x400000000ull
            | 0x8000000000000000ull;

        g_guiTexVramCursor = cursor + 1024 + (1 << (w + h));
        *(unsigned long long *)d = reg;

        if (slot < 64) {
            unsigned char *e = g_guiTexSlotTable + slot * 16;

            *(short *)(e + 6) = (short)(cursor >> 8);
            *(short *)(e + 4) = 0;
            *(int *)(e + 0) = (int)(*(char **)(r + R_TEXDATA)
                                    + (*(unsigned short *)(d + 10) << 4));
            *(int *)(e + 8) = (int)(*(char **)(r + R_TEXDATA)
                                    + (*(unsigned short *)(d + 8) << 4));
            e[12] = d[12];
            e[13] = d[14];
            *(short *)(e + 14) = (short)((cursor + 1024) >> 8);
            g_guiTexSlotCount = slot + 1;
        }
    }

    guiEmitDrawGifStatePacket_Metropolis();

    if (g_guiWideScaleFlag != 0) {
        *(float *)(s + 0) = *(float *)(s + 0) * 1.1800001f;
        *(float *)(s + 40) = *(float *)(s + 40) * 1.1259999f;
    }

    guiScaleMatrix_0x451f48(s + 48, s + 48, 166.666000f);

    g_guiBaseScaleX = (float)(g_screenWidth >> 1) / g_renderProjectionScalarX;
    g_guiBaseScaleY = -((float)(g_screenHeight >> 1) / g_renderProjectionScalarY);
    if (g_guiHalfHeightFlag[173] != 0) {
        g_guiBaseScaleY = g_guiBaseScaleY * 0.75000006f;
    }
    guiConcatMatrix_0x452a90(state, &g_guiBaseScaleX, scratch);

    *(float *)(state + 52) = *(float *)(state + 52)
                           + ((float)g_hudOriginY + y * 16.0f);
    *(float *)(state + 48) = *(float *)(state + 48)
                           + ((float)g_hudOriginX + x * 16.0f);
    guiBuildDrawStateOnStack((void *)SPR_STATE);

    if (*(short *)(r + R_FRAMECOUNT) != 0) {
        guiBuildAnimPoseMatrices_Metropolis(resource, (void *)SPR_POSES, frame);
    }
    if (*(int *)(r + R_ALTFLAG) == 0) {
        guiTransformVerts_0x469ae8(*(void **)(r + R_VERTS), state,
                                   *(short *)(r + R_VERTCOUNT), packed);
    } else {
        guiTransformVertsAlt_0x469c28(*(void **)(r + R_VERTS), state,
                                      *(short *)(r + R_VERTCOUNT),
                                      *(int *)(r + R_ALTARG), packed);
    }

    texWord = ((0x8000ull << 29) | 0x9980ull) << 19 | 0x7ffbull;
    {
        unsigned char *q;
        int stride;

        if (*(short *)(r + R_TEXCOUNT) == 0) {
            q = *(unsigned char **)(r + R_QUADS) + 4;
            stride = 76;
        } else {
            q = *(unsigned char **)(r + R_QUADS);
            stride = 92;
        }

        for (i = 0; i < *(short *)(r + R_QUADCOUNT); i++, q += 4) {
            unsigned char *chain;
            unsigned char *body;
            int lane;

            if (*(short *)(r + R_TEXCOUNT) != 0
                && (*(int *)q >> 8) == -1) {
                if (q[0] < *(short *)(r + R_TEXCOUNT)) {
                    texWord = *(unsigned long long *)
                        (*(char **)(r + R_TEXDESC) + (q[0] << 4));
                } else {
                    texWord = ((0x8000ull << 29) | 0x9980ull) << 19 | 0x7ffbull;
                }
                i--;                      /* consumes a record, not an iteration */
                continue;
            }

            chain = g_hudDmaChainCursor;
            *(unsigned int *)(chain + 0) = 0x10000008u;
            chain = g_hudDmaChainCursor;
            *(unsigned int *)(chain + 4) = 0u;
            chain = g_hudDmaChainCursor;
            *(unsigned int *)(chain + 8) = 0u;
            chain = g_hudDmaChainCursor;
            *(unsigned int *)(chain + 12) = 0x50000008u;
            chain = g_hudDmaChainCursor;

            /* `lq`/`sq`: the reason this file is matchable: NO. */
            *(unsigned long long *)(chain + 16) =
                *(unsigned long long *)(g_guiQuadTemplate);
            *(unsigned long long *)(chain + 24) =
                *(unsigned long long *)(g_guiQuadTemplate + 8);
            g_hudDmaChainCursor = chain + 16;

            body = g_hudDmaChainCursor + 16;
            g_hudDmaChainCursor = body;
            *(unsigned long long *)(chain + 32) = texWord;
            *(unsigned long long *)(body + 8) = (unsigned long long)stride;

            /* Four blocks, written out as four blocks. Retail has no loop here and
             * the index order is 0, 1, 3, 2 -- a lookup table would be a different
             * function and would invite reordering it. */
            {
                unsigned char *v;

                v = (unsigned char *)SPR_VERTS + (q[0] << 5);
                *(unsigned long long *)(body + 16) = *(unsigned long long *)(v + 0);
                *(unsigned long long *)(body + 24) = *(unsigned long long *)(v + 8);
                *(unsigned long long *)(body + 32) = *(unsigned long long *)(v + 16);

                v = (unsigned char *)SPR_VERTS + (q[1] << 5);
                *(unsigned long long *)(body + 40) = *(unsigned long long *)(v + 0);
                *(unsigned long long *)(body + 48) = *(unsigned long long *)(v + 8);
                *(unsigned long long *)(body + 56) = *(unsigned long long *)(v + 16);

                v = (unsigned char *)SPR_VERTS + (q[3] << 5);
                *(unsigned long long *)(body + 64) = *(unsigned long long *)(v + 0);
                *(unsigned long long *)(body + 72) = *(unsigned long long *)(v + 8);
                *(unsigned long long *)(body + 80) = *(unsigned long long *)(v + 16);

                v = (unsigned char *)SPR_VERTS + (q[2] << 5);
                *(unsigned long long *)(body + 88) = *(unsigned long long *)(v + 0);
                *(unsigned long long *)(body + 96) = *(unsigned long long *)(v + 8);
                *(unsigned long long *)(body + 104) = *(unsigned long long *)(v + 16);
            }
            g_hudDmaChainCursor = g_hudDmaChainCursor + 112;
        }
    }
}
