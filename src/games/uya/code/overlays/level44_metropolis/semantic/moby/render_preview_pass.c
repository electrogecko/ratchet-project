/* Moby mode-2 preview render pass (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

typedef struct Task13QwordCopy {
    unsigned long long lo;
    unsigned long long hi;
} Task13QwordCopy;

extern void mobyRenderMode2PreviewPreHookNoop_Metropolis(void);
extern void mobyRenderMode2PreviewPostHookNoop_Metropolis(void);
extern void mobyRenderBeginPass_Metropolis(void);
extern void mobyRenderFlushPass_Metropolis(void);
extern void mobyRenderClearVuScratchPoseBuffer_Metropolis(void);
extern void mobyRenderSaveVuScratchPoseBuffer_Metropolis(void);
extern void mobyRenderRestoreVuScratchPoseBuffer_Metropolis(void);
extern void mobyRenderDrawRange_Metropolis(void *first, int count);
extern void mobyRenderDrawAll_Metropolis(void);
extern void mobySetPackedPathColorWord_Metropolis(Moby *m, int color, int a, int b,
                                                  int c);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);
extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void renderQueueMainDrawEnvPacketWrapper_Metropolis(void);
extern void renderEmitViewportTransitionOverlay_Metropolis(void *state,
                                                           const void *quad,
                                                           long long texture);
extern void vaFastDrawQuadReal_Metropolis(void *quad, int a, int b);
extern void vaVU0_addGSRegister_Metropolis(int reg, long long value);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);
extern void metropolisRecoveredDirectCall_00449820(int a, int b, float t);

extern void matrix_unit(float *m);
extern void matrix_rotate_x(float *dst, const float *src, float angle);
extern void matrix_rotate_y(float *dst, const float *src, float angle);
extern void matrix_rotate_z(float *dst, const float *src, float angle);

/* The preview request block, or NULL when nothing is being previewed.
 *
 *   +0x00 q  camera position, one quadword
 *   +0x10 f  camera rotation about X   +0x14 Y   +0x18 Z
 *   +0x20 w  quad position array, one quadword per vertex
 *   +0x24 f  U scale        +0x28 f  V scale
 *   +0x2c w  quad count
 *   +0x30 w  non-zero: also emit the viewport transition overlay per quad
 *   +0x40 w  up to four moby slots, terminated by the first NULL
 */
extern void *g_mobyPreviewRequest;              /* 0x2591d0 */

extern unsigned char g_renderCameraPosition[];  /* 0x249fc0, one quadword */
extern unsigned char g_renderCameraMatrix[];    /* 0x249fe0, 64 bytes */
extern float g_renderProjectionScalar;          /* 0x259a30 */
extern unsigned char g_renderWorldMatrix[];     /* 0x262a00, 64 bytes */
extern void *g_mobyPoolStart;                   /* 0x2485dc */
extern long long g_previewQuadTexture;          /* 0x240500 */

/* Four gp-relative quadwords forming one matrix, and the quad's UV/colour
 * sources next to them. */
extern unsigned char g_previewSourceMatrix[];   /* 0x1d6eb0, %gp_rel -0x5a00 */
extern float g_previewQuadU[4];                 /* 0x1d6e88 */
extern float g_previewQuadV[4];                 /* 0x1d6e98 */
extern int g_previewQuadColor;                  /* 0x1d6f00 */

#define PREVIEW_SLOTS 4
#define MOBY_BYTES 0x100
#define PREVIEW_HIGHLIGHT 0x00404040
#define UV_BIAS 0.5f

/* The quad descriptor `vaFastDrawQuadReal` takes, 0x90 bytes, four vertices. */
typedef struct {
    unsigned char pos[4][16];      /* +0x00 */
    int color[4];                  /* +0x40 */
    struct { float u, v; } uv[4];  /* +0x50 */
    long long mode;                /* +0x70 */
    long long texture;             /* +0x78 */
    long long tag0;                /* +0x80 */
    long long tag1;                /* +0x88 */
} PreviewQuad;

/* mobyRenderMode2PreviewPass  270 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `metropolisRecoveredDirectCall_00449820` is unnamed and its three
 *            arguments are reproduced as constants; what it configures is not
 *            established here.
 *
 * Renders the preview scene -- up to four mobys under a private camera, followed by
 * a run of textured quads. It takes no arguments; everything comes from the request
 * block at 0x2591d0, and a NULL there means "no preview", in which case the pass
 * degenerates to `mobyRenderDrawAll`.
 *
 * ## Every piece of global render state it touches is saved and restored
 *
 * The camera matrix at 0x249fe0, the quadword at 0x249fc0 immediately below it, and
 * the projection scalar at 0x259a30 are all copied out before the preview camera is
 * installed and copied back afterwards. The scalar is held in `$f20` across the
 * whole body -- a callee-saved FPU register, which is what makes it survive the
 * dozen calls in between.
 *
 * Note the quadword at 0x249fc0 is **not** part of the 64-byte matrix; it is one
 * quadword before it, saved separately with `lq`/`sq`. Treating 0x249fc0..0x24a01f
 * as one 80-byte block would restore it correctly by accident and describe the
 * layout wrongly.
 *
 * ## Rows 1 and 2 of the world matrix are swapped in transit
 *
 * The 64-byte matrix at 0x262a00 is assembled from four consecutive gp-relative
 * quadwords, but not in order: source rows 0 and 3 land in place while **rows 1 and
 * 2 are exchanged**. Four `sq`s at +0x00, +0x30, +0x20, +0x10 from sources loaded in
 * ascending order. Reproduced as written -- an axis swap is exactly the kind of
 * thing that is deliberate in a render path and looks like a transcription slip.
 *
 * ## The slot loop stops at the first NULL, and the flag is cleared by a second walk
 *
 * Both loops break on the first empty slot rather than skipping it, so a gap makes
 * the later slots invisible. The highlight bit (bit 0 of the moby's `+0x34`) is set
 * in the first walk and cleared in a second one after the draw, which is why the
 * walk is written twice rather than the flag being cleared inline: the draw has to
 * happen with all of them set.
 *
 * ## One moby draws in place; several are copied to the stack first
 *
 * With exactly one slot filled, `mobyRenderDrawRange(slot[0], 1)` draws it where it
 * lives. With more, all four slots are copied into a 1024-byte stack buffer -- a
 * whole `Moby` each, `sizeof(Moby) == 0x100` -- and the range is drawn from there.
 * So the multi-moby path renders *copies*, and anything the render path writes back
 * into a moby is discarded for the preview. The single-moby path does not have that
 * property, which is a behavioural difference between one and two previewed objects
 * that nothing in the call site hints at.
 *
 * The copy loop counts 3 down to 0 inclusive -- four iterations -- and advances the
 * destination only when a slot was non-NULL, so the copies are packed even though
 * the source walk is not.
 *
 * ## The quad loop consumes four vertices per iteration
 *
 * The cursor advances by 4 and is shifted left by 4 to index the position array, so
 * each iteration builds one quad from four consecutive quadwords. UVs are
 * `scale * source + 0.5`, taken from two four-float gp arrays; the 0.5 is the usual
 * half-texel bias and is added after the scale, not before.
 *
 * The loop bound is re-read from the request block **every iteration** -- the
 * pointer at 0x2591d0 is dereferenced again and `+0x2c` reloaded -- so a callee that
 * shortens or replaces the request mid-loop is respected. That is why the count is
 * not hoisted.
 */
void mobyRenderMode2PreviewPass_Metropolis(void)
{
    unsigned char savedMatrix[64];
    unsigned char savedCameraPos[16];
    unsigned char mobyCopies[PREVIEW_SLOTS * MOBY_BYTES];
    float previewMatrix[16];
    PreviewQuad quad;

    unsigned char *state;
    float savedScalar;
    int filled = 0;
    int i;

    mobyRenderMode2PreviewPreHookNoop_Metropolis();

    state = (unsigned char *)g_mobyPreviewRequest;
    if (state == 0) {
        mobyRenderDrawAll_Metropolis();
        mobyRenderMode2PreviewPostHookNoop_Metropolis();
        return;
    }

    mobyRenderBeginPass_Metropolis();
    mobyRenderClearVuScratchPoseBuffer_Metropolis();
    mobyRenderSaveVuScratchPoseBuffer_Metropolis();

    for (i = 0; i < PREVIEW_SLOTS; i++) {
        Moby *mb = *(Moby **)(state + 0x40 + i * 4);

        if (mb == 0) {
            break;
        }
        mobySetPackedPathColorWord_Metropolis(mb, PREVIEW_HIGHLIGHT, 14, 0, 0);
        filled++;
        *(unsigned short *)((char *)mb + 0x34) |= 1;
    }

    mobyRenderDrawRange_Metropolis(g_mobyPoolStart, -1);

    for (i = 0; i < PREVIEW_SLOTS; i++) {
        Moby *mb = *(Moby **)(state + 0x40 + i * 4);

        if (mb == 0) {
            break;
        }
        *(unsigned short *)((char *)mb + 0x34) &= (unsigned short)~1;
    }

    /* Save the camera, install the preview one. */
    memCopyBlock16_Metropolis(savedMatrix, g_renderCameraMatrix, 64);
    *(Task13QwordCopy *)savedCameraPos =
        *(const Task13QwordCopy *)g_renderCameraPosition;
    savedScalar = g_renderProjectionScalar;

    metropolisRecoveredDirectCall_00449820(8, 8, 1.0f);

    matrix_unit(previewMatrix);
    matrix_rotate_x(previewMatrix, previewMatrix, *(float *)(state + 0x10));
    matrix_rotate_y(previewMatrix, previewMatrix, *(float *)(state + 0x14));
    matrix_rotate_z(previewMatrix, previewMatrix, *(float *)(state + 0x18));
    memCopyBlock16_Metropolis(g_renderCameraMatrix, previewMatrix, 64);

    *(Task13QwordCopy *)g_renderCameraPosition =
        *(const Task13QwordCopy *)state;
    renderRefreshCameraBasisVectors_Metropolis();

    /* Four source quadwords, four destinations, rows 1 and 2 exchanged. */
    *(Task13QwordCopy *)(g_renderWorldMatrix + 0x00) =
        *(const Task13QwordCopy *)(g_previewSourceMatrix + 0x00);
    *(Task13QwordCopy *)(g_renderWorldMatrix + 0x20) =
        *(const Task13QwordCopy *)(g_previewSourceMatrix + 0x10);
    *(Task13QwordCopy *)(g_renderWorldMatrix + 0x10) =
        *(const Task13QwordCopy *)(g_previewSourceMatrix + 0x20);
    *(Task13QwordCopy *)(g_renderWorldMatrix + 0x30) =
        *(const Task13QwordCopy *)(g_previewSourceMatrix + 0x30);

    if (filled == 1) {
        mobyRenderDrawRange_Metropolis(*(void **)(state + 0x40), 1);
    } else {
        unsigned char *dst = mobyCopies;

        for (i = 0; i < PREVIEW_SLOTS; i++) {
            Moby *mb = *(Moby **)(state + 0x40 + i * 4);

            if (mb != 0) {
                memCopyBlock16_Metropolis(dst, mb, MOBY_BYTES);
                dst += MOBY_BYTES;
            }
        }
        mobyRenderDrawRange_Metropolis(mobyCopies, filled);
    }

    renderQueueMainDrawEnvPacketWrapper_Metropolis();

    /* Put everything back before the quads go out. */
    g_renderProjectionScalar = savedScalar;
    renderRefreshProjectionScalars_Metropolis();
    memCopyBlock16_Metropolis(g_renderCameraMatrix, savedMatrix, 64);
    *(Task13QwordCopy *)g_renderCameraPosition =
        *(const Task13QwordCopy *)savedCameraPos;
    renderRefreshCameraBasisVectors_Metropolis();

    vaVU0_addGSRegister_Metropolis(66, 0x0000008000000044LL);
    vaVU0_addGSRegister_Metropolis(8, 5);
    gfxEmitWorldGifStatePacket_Metropolis();
    mobyRenderRestoreVuScratchPoseBuffer_Metropolis();
    mobyRenderFlushPass_Metropolis();

    state = (unsigned char *)g_mobyPreviewRequest;
    if (*(int *)(state + 0x2C) > 0) {
        int cursor = 0;
        int index = 0;

        do {
            int k;

            for (k = 0; k < 4; k++) {
                quad.color[k] = g_previewQuadColor;
            }
            quad.mode = 5;
            quad.texture = g_previewQuadTexture;
            quad.tag0 = 0x0000FF9000000260LL;
            quad.tag1 = 0x0000008000000044LL;

            for (k = 0; k < 4; k++) {
                quad.uv[k].u =
                    *(float *)(state + 0x24) * g_previewQuadU[k] + UV_BIAS;
                quad.uv[k].v =
                    *(float *)(state + 0x28) * g_previewQuadV[k] + UV_BIAS;
                *(Task13QwordCopy *)quad.pos[k] =
                    *(const Task13QwordCopy *)(
                        *(unsigned char **)(state + 0x20) + (cursor + k) * 16);
            }

            vaFastDrawQuadReal_Metropolis(&quad, 0, 0);

            if (*(int *)(state + 0x30) != 0) {
                renderEmitViewportTransitionOverlay_Metropolis(
                    state,
                    *(unsigned char **)(state + 0x20) + cursor * 16,
                    g_previewQuadTexture);
            }

            index += 1;
            cursor += 4;
            state = (unsigned char *)g_mobyPreviewRequest;
        } while (index < *(int *)(state + 0x2C));
    }

    mobyRenderMode2PreviewPostHookNoop_Metropolis();
}
