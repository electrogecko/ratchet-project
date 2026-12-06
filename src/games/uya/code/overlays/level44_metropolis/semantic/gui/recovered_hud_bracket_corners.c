/* Recovered HUD bracket corner/edge draw (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define O_RES_KEY12  20688   /* four words, all resource key 12  (batch 26) */
#define O_RES_KEY13  20704   /* four words, all resource key 13 */

extern unsigned char *g_guiMissionDefBlock; /* 0x242bd0 */
extern int g_guiBracketStyle;               /* 0x242a94 */
extern int g_guiBracketResIndex;            /* 0x241298 -- gp-28328 AND absolute */
extern float g_renderProjectionScalar;      /* 0x259a30 = 0x259980 + 176 */

extern int guiGetWideScaleFlag_Metropolis(void);                 /* 0x4c43a8 */
extern void guiSetWideScaleFlag_Metropolis(int flag);            /* 0x4c43a0 */
extern int guiGetWideLayoutScaleMode_Metropolis(void);           /* 0x4c5590 */
extern void renderRefreshProjectionScalars_Metropolis(void);     /* 0x448e00 */
extern void guiDrawAnimAtFrame_Metropolis(void *res, unsigned int packed, float x,
                                          float y, float sx, float sy, float frame);

/* guiDrawHudBracketCorners_Metropolis  0x4c7308  824 bytes / 206 instructions
 * name     : TSV name retained.
 * contract : (void *objects, int colorHi, int colorLo, float top, float bottom,
 *             float left, float right) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the six draws are named corner/edge from their coordinate arithmetic, not
 *            from art. The twelve layout constants are transcribed. `0x242a94`'s
 *            three-way style test has no writer in this batch.
 *
 * ## THE EARLY RETURN LEAKS BOTH SAVED STATES
 *
 *     jal   0x4c43a8           ; save the wide-scale flag into $20
 *     jal   0x4c43a0 ($4 = 0)  ; CLEAR it
 *     lw    $2,11216($2)       ; 0x242bd0
 *     beqz  $2,epilogue        ; <- jumps past BOTH restores
 *
 * The flag is cleared *before* the null-map test, and the test jumps straight to the
 * `ld` block at 0x4c75f4 -- skipping `guiSetWideScaleFlag($20)` at 0x4c75ec and the
 * projection-scalar restore at 0x4c75e4. A null map therefore leaves the wide-scale
 * flag cleared permanently, which changes `guiMeasureAnimBounds` for every later
 * caller. Reproduce it; restructuring the guard to run before the save fixes a bug the
 * original has.
 *
 * The projection save/restore is the same `0.62f` bracket as
 * `guiMemoryMapRenderMissionDefOverlay` and `guiTextBracketWidgetRenderScaled` -- third
 * function in this cluster carrying it, with both stores in `jal` delay slots.
 *
 * ## IT SUPPRESSES THE WIDE-SCALE CORRECTION FOR THE DURATION OF THE DRAW
 *
 * Clearing `0x245240` around six `guiDrawAnimAtFrame` calls means the 1.18/1.126 pair
 * `guiMeasureAnimBounds` applies is *off* for these brackets, and back on afterwards.
 * The two wide-screen mechanisms in this cluster are independent: this one is switched,
 * `g_guiWideLayoutScaleA`/`B` is not.
 *
 * ## THE FRAME INDEX IS TWO SEPARATE LINEAR MAPS OF THE BOX DIMENSIONS
 *
 *     vertical:   frame = ((bottom - top) - 26.0f) / 112.0f * 0.3110012f + 0.0375f
 *     horizontal: frame = ((right - left) - 150.0f) / 306.0f * 0.4329972f + 0.1020000f
 *
 * The first drives the two corner draws, the second is recomputed into the same
 * register (`$f23`) for the four edge draws. Neither is clamped -- a box smaller than
 * 26 or 150 units gives a negative frame, which `guiDrawAnimAtFrame` passes through to
 * `guiEmitAnimDrawPackets` untested.
 *
 * ## THE SCALE IS A THREE-WAY STYLE SELECT WITH A GAP AT 4 AND ABOVE
 *
 *     lw $3,10900($3)          ; 0x242a94
 *     bne $3,$2,...            ; == 1 -> 1.5f
 *     slti $2,$3,2 / bnez ...  ; < 2 (i.e. 0 or negative) -> keep 1.0f
 *     slti $2,$3,4 / beqz ...  ; >= 4 -> keep 1.0f
 *     lui $1,0x4000 ...        ; 2 or 3 -> 2.0f
 *
 * Style 1 gives 1.5, styles 2-3 give 2.0, everything else keeps the 1.0 established
 * before the dispatch. The `add.s $f23,$f0,$f2` that completes the vertical frame sits
 * in the **delay slot of the `bne` that tests style 1**, so it runs on every path.
 *
 * ## THE Y SCALE IS 0.9 IN WIDE-LAYOUT MODE, VIA A SECOND, UNRELATED FLAG
 *
 *     jal  0x4c5590            ; guiGetWideLayoutScaleMode
 *     ...
 *     bne  $2,$3,skip          ; mode == 1
 *     lw   $2,-28328($28)      ; delay slot: the resource index, loaded either way
 *     lui  $1,0x3f66 / ori $1,$1,0x6666    ; 0.9f
 *   skip: neg.s $f22,$f24 / mul.s $f21,$f21,$f24
 *
 * `0.9f` is the same constant `guiSetWideLayoutScaleMode` writes to
 * `g_guiWideLayoutScaleB` -- rebuilt here rather than read from the global. So the
 * function consults **both** wide-screen mechanisms: it suppresses one and duplicates
 * the other's constant.
 *
 * `$f22` is `-$f24`, so the six draws use `(-s, +s)`, `(+s, +s)`, `(-s, +s)`,
 * `(+s, +s)`, `(-s, -s)`, `(+s, -s)` as their scale pairs -- X and Y mirrored per
 * corner.
 *
 * ## THE COLOUR IS PACKED FROM TWO ARGUMENTS BY SHIFT-AND-OR
 *
 *     sll $17,$17,0x18
 *     or  $17,$17,$19
 *
 * Argument 2 becomes the top byte and argument 3 the low 24 bits, matching what
 * `guiDrawAnimAtFrame` tests with `sra $2,$17,0x18` -- so argument 2 is the alpha the
 * draw gate reads.
 *
 * ## THE FIRST TWO DRAWS READ THE SAME RESOURCE WORD BY TWO DIFFERENT ROUTES
 *
 *     addiu $16,$18,20688 / sll $2,$2,0x2 / addu $2,$16,$2 / lw $4,0($2)
 *     ... lw $2,4760($2) / sll $2,$2,0x2 / addu $16,$16,$2 / lw $4,0($16)
 *
 * `$16` still holds `objects + 20688` at the second site, and the index is reloaded
 * from the same global through a different base -- so both loads land on
 * `objects + 20688 + index*4`. Batch 26 showed all four words there hold resource key
 * 12 anyway, so the index is immaterial; the two routes are not.
 *
 * The remaining four draws use `objects + 20704 + index*4` (key 13), with the index
 * reloaded and re-shifted **four more times**, once per call.
 *
 * ## objdump ELIDES FOUR `nop`s
 *
 * 202 listed against `824 / 4 = 206`, at 0x4c73f0 and 0x4c7528 -- both covering
 * `div.s` latency. One of the nine functions the pre-batch triage flagged.
 */
void guiDrawHudBracketCorners_Metropolis(void *objects, int colorHi, int colorLo,
                                         float top, float bottom, float left,
                                         float right)
{
    char *o = (char *)objects;
    int savedFlag = guiGetWideScaleFlag_Metropolis();
    float savedProj;
    float scale = 1.0f, scaleY = 1.0f, negScale;
    float frame;
    unsigned int packed;
    void *res12, *res13;

    guiSetWideScaleFlag_Metropolis(0);

    if (g_guiMissionDefBlock == 0) {
        return;                       /* leaks the cleared flag */
    }

    savedProj = g_renderProjectionScalar;
    g_renderProjectionScalar = 0.62f;
    renderRefreshProjectionScalars_Metropolis();

    frame = ((bottom - top) - 26.0f) / 112.0f * 0.31100121f + 0.037500001f;
    if (g_guiBracketStyle == 1) {
        scale = 1.5f;
    } else if (g_guiBracketStyle >= 2 && g_guiBracketStyle < 4) {
        scale = 2.0f;
    }

    if (guiGetWideLayoutScaleMode_Metropolis() == 1) {
        scaleY = 0.89999998f;         /* rebuilt, not read from 0x249258 */
    }
    negScale = -scale;
    scaleY = scaleY * scale;

    packed = ((unsigned int)colorHi << 24) | (unsigned int)colorLo;
    res12 = *(void **)(o + O_RES_KEY12 + g_guiBracketResIndex * 4);

    guiDrawAnimAtFrame_Metropolis(res12, packed, left, top, negScale, scaleY, frame);
    res12 = *(void **)(o + O_RES_KEY12 + g_guiBracketResIndex * 4);   /* same word */
    guiDrawAnimAtFrame_Metropolis(res12, packed, right, top, scale, scaleY, frame);

    frame = ((right - left) - 150.0f) / 306.0f * 0.43299720f + 0.10199997f;

    res13 = *(void **)(o + O_RES_KEY13 + g_guiBracketResIndex * 4);
    guiDrawAnimAtFrame_Metropolis(res13, packed, left + 16.0f, top,
                                  negScale, scale, frame);
    res13 = *(void **)(o + O_RES_KEY13 + g_guiBracketResIndex * 4);
    guiDrawAnimAtFrame_Metropolis(res13, packed, right - 16.0f, top,
                                  scale, scale, frame);
    res13 = *(void **)(o + O_RES_KEY13 + g_guiBracketResIndex * 4);
    guiDrawAnimAtFrame_Metropolis(res13, packed, left + 16.0f, bottom,
                                  negScale, negScale, frame);
    res13 = *(void **)(o + O_RES_KEY13 + g_guiBracketResIndex * 4);
    guiDrawAnimAtFrame_Metropolis(res13, packed, right - 16.0f, bottom,
                                  scale, negScale, frame);

    g_renderProjectionScalar = savedProj;
    renderRefreshProjectionScalars_Metropolis();
    guiSetWideScaleFlag_Metropolis(savedFlag);
}
