/* Recovered player-HUD bundle mission-def render pass (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define B_IMG_580   580
#define B_IMG_640   640
#define B_IMG_1180  1180
#define B_IMG_1240  1240
#define B_IMG_1300  1300
#define B_IMG_1360  1360
#define B_IMG_1420  1420
#define B_IMG_1576  1576
#define B_ICON_1480 1480
#define B_ICON_1528 1528
#define B_ICON_BASE 1636   /* eight icons, stride 48 */
#define B_TRACK5    2704

extern float g_renderProjectionScalar;   /* 0x259a30 */
extern unsigned int g_guiMissionColors[];/* gp-10512 .. gp-10492 */
extern void *g_hudNotifyPromptTable;     /* 0x2483c8 -- indexed by player */

extern void *vaGetMissionDef_Metropolis(int player);                     /* 0x4dfbe8 */
extern void renderRefreshProjectionScalars_Metropolis(void);             /* 0x448e00 */
extern void guiSetWideScaleFlag_Metropolis(int flag);                    /* 0x4c43a0 */
extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *o);         /* 0x4c55a8 */
extern float *guiBehaviorGetScalarPtr_0x4c55a0(void *o);                 /* 0x4c55a0 */
extern void guiAnimImageBehaviorRender_Metropolis(void *o);              /* 0x4c5a88 */
extern void guiHudIconBehaviorRender_Metropolis(void *o);                /* 0x4c6030 */
extern void guiBehaviorSetVisibleFloat_Metropolis(void *o, int v);       /* 0x4c55f0 */
extern void guiListDrawTail_0x4c1548(int a, int b);
extern void guiPromptRowLayout_0x4c6720(int player, int count, void *a, void *b,
                                        void *colors);

/* guiPlayerHudBundleRenderMissionDef_Metropolis  0x4cae48  1148 bytes / 287 instructions
 * name     : TSV name retained.
 * contract : (void *bundle, int player) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x4c6720` and `0x4c1548` are outside this task's scope. The seven
 *            `$gp` colour words are named by address. `0x3a18a0`'s 28-byte stride
 *            record is read for one word only.
 *
 * ## THE PROJECTION BRACKET IS CONDITIONAL HERE, UNLIKE THE OTHER THREE
 *
 *     lwc1  $f20,176($2)       ; save
 *     c.eq.s $f20,$f0          ; already 0.62f?
 *     bc1t  skip
 *     jal   0x448e00 / swc1 $f0,176($2)
 *     ... and the restore is guarded by the SAME comparison
 *
 * Batches 12, 16 and 35 all save, install `0.62f` and refresh unconditionally. This one
 * skips both the install and the restore when the value is already `0.62f` -- so the
 * refresh call count depends on the caller's state. Four functions carry the bracket
 * and this is the only guarded copy.
 *
 * ## IT *SETS* THE WIDE-SCALE FLAG, WHERE `guiDrawHudBracketCorners` CLEARS IT
 *
 *     addiu $4,$0,1 / jal 0x4c43a0      ; before the draws
 *     ... 200 instructions ...
 *     jal 0x4c43a0 / daddu $4,$0,$0     ; on the way out
 *
 * And the early-return path at 0x4cb288 goes **through** the clear, so unlike
 * `guiDrawHudBracketCorners` (batch 35) this function does not leak the flag -- it
 * always exits with it zero, whatever it was on entry. Two functions, same global,
 * opposite senses, and only one of them has the leak.
 *
 * ## THE EARLY-OUT INDEXES A 28-BYTE RECORD AND READS ONE WORD
 *
 *     jal  0x4dfbe8            ; vaGetMissionDef(player)
 *     lw   $3,9540($2)
 *     mult $3,$3,$4            ; * 28
 *     lw   $4,0($3 + 0x3a18a0)
 *     bnez $4,exit
 *
 * A nonzero word suppresses the entire render. `+9540` is the same player-record field
 * `matchHudPushScoreEvent` (batch 22) compares against its actor argument.
 *
 * ## SEVEN COLOUR CELLS, AND EACH STORE LANDS IN THE *NEXT* CALL'S DELAY SLOT
 *
 *     jal 0x4c55a8 ($4 = cell N)
 *     ... lw $3,-105xx($28) ...
 *     jal 0x4c55a8 ($4 = cell N+1)
 *     sw  $3,0($2)             ; delay slot: writes cell N's pointer, which $2 still holds
 *
 * So the store for each cell is issued while the *next* getter is already in flight.
 * Five distinct `$gp` words feed seven cells -- `gp-10512` and `gp-10500` are each used
 * twice, for `+580`/`+1360` and `+1300`/`+1420`.
 *
 * ## TWENTY-TWO CALLS THAT NEGATE A SCALAR IN PLACE, IN THREE UNROLLED RUNS
 *
 *     jal 0x4c55a0 / lwc1 $f0,0($2) / neg.s $f0,$f0 / swc1 $f0,0($2)
 *
 * Seven renders, then five negate-and-store, then five renders, then five more
 * negate-and-store, then one render. Each `swc1` again lands in the following `jal`'s
 * delay slot. The negation is applied **twice** to `+580`..`+1180`, so those five end
 * where they started -- an artefact that only shows up if you track the runs.
 *
 * ## THE ICON LOOP RUNS EIGHT TIMES AND WALKS TWO CURSORS 48 BYTES APART
 *
 * `$23` steps the colour cells from `+1636` and `40($29)` steps a parallel record by
 * **28** bytes -- two different strides driven by one counter, the same shape as
 * `guiMemoryMapUpdatePlayerHudBundles` (batch 12).
 *
 * The prompt-table lookup `0x2483c8 + player*4` is the global `hudNotifyResetPromptState`
 * publishes (batch 6). A null entry, or a `+24` count of zero or less, skips the row
 * layout call but **not** the colour merge that follows it.
 *
 * ## A `nop` DELAY LOOP, AND objdump HIDES FIVE OF ITS INSTRUCTIONS
 *
 *     addiu $2,$0,7 / addiu $2,$2,-1
 *     ...                      ; five zero words
 *     bgez $2,0x4cb198 / addiu $2,$2,-1
 *
 * This is one of the nine elision functions -- 282 listed against `1148/4 = 287`. The
 * missing words are inside the loop body, so it is a timing delay, not padding. Same
 * construction as `guiMemoryMapInit` (batch 25).
 *
 * ## THE VIRTUAL DISPATCH LOOP READS ITS FUNCTION POINTER FROM A PARALLEL ARRAY
 *
 *     lw $3,0($19)             ; $19 = bundle + 1672 = icon + 36
 *     lw $2,8($3)
 *     jalr $2
 *
 * `+36` of each 48-byte icon holds a vtable pointer and slot 2 is the render entry --
 * so the eight icons are dispatched virtually while `+1480` and `+1528` get a direct
 * `guiHudIconBehaviorRender` call two instructions later. Same object type, two calling
 * conventions in one function.
 */
void guiPlayerHudBundleRenderMissionDef_Metropolis(void *bundle, int player)
{
    char *b = (char *)bundle;
    float savedProj;
    void *rec;
    int i;
    char *icon, *iconVt;
    char *colorCell;
    char *rowRec;

    rec = vaGetMissionDef_Metropolis(player);
    if (*(int *)(0x3a18a0 + *(int *)((char *)rec + 9540) * 28) != 0) {
        guiSetWideScaleFlag_Metropolis(0);
        return;
    }

    savedProj = g_renderProjectionScalar;
    if (savedProj != 0.62f) {
        g_renderProjectionScalar = 0.62f;
        renderRefreshProjectionScalars_Metropolis();
    }

    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_580)  = g_guiMissionColors[0];
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_1240) = g_guiMissionColors[1];
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_640)  = g_guiMissionColors[2];
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_1300) = g_guiMissionColors[3];
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_1180) = g_guiMissionColors[4];
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_1360) = g_guiMissionColors[0];
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_1420) = g_guiMissionColors[3];

    guiSetWideScaleFlag_Metropolis(1);
    guiListDrawTail_0x4c1548(71, 0x000513f1);

    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_580);
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1240);
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_640);
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1300);
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1180);
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1360);
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1420);

    {
        float *p;

        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_580);  *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_1240); *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_640);  *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_1300); *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_1180); *p = -*p;

        guiAnimImageBehaviorRender_Metropolis(b + B_IMG_580);
        guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1240);
        guiAnimImageBehaviorRender_Metropolis(b + B_IMG_640);
        guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1300);
        guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1180);

        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_580);  *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_1240); *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_640);  *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_1300); *p = -*p;
        p = guiBehaviorGetScalarPtr_0x4c55a0(b + B_IMG_1180); *p = -*p;
    }
    guiAnimImageBehaviorRender_Metropolis(b + B_IMG_1576);

    colorCell = b + B_ICON_BASE;
    rowRec = 0;
    for (i = 7; i >= 0; i--) {
        void *entry = ((void **)g_hudNotifyPromptTable)[player];

        if (entry != 0) {
            char *row = (char *)rowRec + *(int *)entry;

            if (*(int *)(row + 24) > 0) {
                guiPromptRowLayout_0x4c6720(player, *(int *)(row + 24), 0, 0,
                                            &g_guiMissionColors[5]);
            }
        }
        {
            unsigned int *c = guiBehaviorGetColorPtr_Metropolis(colorCell);

            *c = (*c & 0xff000000u)
                 | (g_guiMissionColors[5] & 0x00ffffffu);
        }
        colorCell += 48;
        rowRec += 28;
    }

    for (i = 7; i >= 0; i--) {
        /* five `nop`s per pass; objdump elides them */
    }

    {
        unsigned int *c;

        c = guiBehaviorGetColorPtr_Metropolis(b + B_ICON_1480);
        *c = (*c & 0xff000000u) | 0x006ec8ffu;
        c = guiBehaviorGetColorPtr_Metropolis(b + B_ICON_1528);
        *c = (*c & 0xff000000u) | 0x006ec8ffu;
    }

    icon = b + B_ICON_BASE;
    iconVt = b + B_ICON_BASE + 36;
    for (i = 7; i >= 0; i--) {
        void (*fn)(void *) = *(void (**)(void *))(*(char **)iconVt + 8);

        fn(icon);
        icon += 48;
        iconVt += 48;
    }

    guiHudIconBehaviorRender_Metropolis(b + B_ICON_1480);
    guiHudIconBehaviorRender_Metropolis(b + B_ICON_1528);
    *guiBehaviorGetColorPtr_Metropolis(b + B_IMG_1576) = 0x706ec8ffu;

    if (*(unsigned char *)(b + B_TRACK5 + 40) == 0) {
        guiBehaviorSetVisibleFloat_Metropolis(b + B_IMG_1576, 0);
    }

    if (savedProj != 0.62f) {
        g_renderProjectionScalar = savedProj;
        renderRefreshProjectionScalars_Metropolis();
    }
    guiSetWideScaleFlag_Metropolis(0);
}
