/* Player-percent HUD: construction and per-frame digit refresh
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * A THIRD OBFUSCATION STORE, AND A READ-BACK WIDTH NOT SEEN BEFORE.
 *
 * uiUpdatePlayerPercentDigits performs two decodes against STORE A --
 * base 0x3b6fe0, stride 255 built as `sll 8` then `subu`, step 5, bound 40,
 * and NO DIVIDE LAYER -- exactly the parameters TASK13_HANDOFF section 8.1
 * publishes.  Together with the Store B and Store E sightings in batch 36 that
 * makes three of the catalogued stores now confirmed inside `ui`.
 *
 * What is new here is the width: both decodes read the assembled word back as
 * a **32-bit float** (`lwc1 $f1,4($29)` / `lwc1 $f0,4($29)`).  Task 18 recorded
 * byte and halfword read-backs; this is neither.  The value is used directly in
 * floating-point arithmetic, so the obfuscated payload is a float, not an
 * integer that happens to be widened.  A decode helper with a fixed integer
 * return type would silently corrupt both of these.
 *
 * Store A has no divide layer, so the result is the raw XOR -- which is why the
 * float read is meaningful at all.  For Store B and E the divide layer means the
 * word is a quotient and a float reinterpretation would be nonsense.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern int  uiGetActiveGroupIndex_Metropolis(void);                        /* 0x4d5e90 */
extern void uiMenuLifecycleNoop_Metropolis(int arg);                       /* 0x4d4e70, EMPTY SHIM */
extern void memFill32_Metropolis(void *dst, int value, int bytes);         /* 0x451c90 */
extern void uiEnsureFrameWidget30_Metropolis(int id);                      /* 0x49bf58 */
extern void uiEnsureFrameWidget48_Metropolis(int id);                      /* 0x49c0c0 */
extern void uiEnsureFrameWidget54_Metropolis(int id);                      /* 0x49c228 */
extern void *levelGetTextureProviderBase_Metropolis(void);                 /* 0x45b3e8 */
extern void vaWidgetSetFrameTexture_Metropolis(int id, void *base, int frame); /* 0x4d5c50 */
extern void vaWidgetSetPosition_Metropolis(int id, float x, float y);      /* 0x4d4e78 */
extern void vaWidgetSetScale_Metropolis(int id, float x, float y);         /* 0x4d5d40 */
extern void vaWidgetSetColor_Metropolis(int id, unsigned int color);       /* 0x4d59c0 */
extern void vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);    /* 0x4d5598 */
extern void vaWidgetSetTexture_Metropolis(int id, unsigned long texture);  /* 0x4d5a98 */
extern void vaWidgetSetFrameContainerFlags_Metropolis(int id, int m, int on); /* 0x4d54a8 */
extern void vaAddFrameToContainer_Metropolis(int parent, int child);       /* 0x4d60d8 */
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int id);         /* 0x4d5ed0 */
extern void uiSetMenuHandleState_Metropolis(void *handle, int state);      /* 0x4d4a28 */
extern void uiUpdatePlayerPercentDigits_Metropolis(void);                  /* 0x49b2b8 */
extern unsigned long uiDigitTextureForValue_Metropolis(int digit);         /* 0x49b2a8 */
extern void *uiInitEngineState_Metropolis(void);                           /* 0x4d4628 */
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);       /* 0x4d4820 */
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int id);      /* 0x4d3de0 */

extern int  *g_uiPlayerCountPtr_Metropolis;             /* 0x2412a0 */
extern void *g_uiEngineSingleton_Metropolis;            /* 0x2493d0 */
extern int   g_uiFrameWidgetClassTag_Metropolis;        /* 0x245e80 */
extern unsigned char g_uiPercentActiveFlag_Metropolis[]; /* 0x243738, per group */
extern void *g_uiPercentPlayerRecord_Metropolis[4];      /* 0x243740 */
extern float g_uiPercentTwoPlayerX_Metropolis;           /* 0x243750 */
extern float g_uiPercentTwoPlayerY_Metropolis;           /* 0x243754 */
extern unsigned char g_uiPercentScratch_Metropolis[4];   /* 0x2488f8 */
extern unsigned char g_obfStoreA_Metropolis[];           /* 0x3b6fe0 */

/* Store A: stride 255, step 5, bound 40 (eight taps), NO divide layer.  The
 * assembled low word is XORed with the KEY ADDRESS and the high word with that
 * result; both words are stored back and the HIGH one is what callers read. */
#define OBF_DECODE_A_FLOAT(key, out)                                          \
    do {                                                                      \
        unsigned char state = *(unsigned char *)(key);                        \
        unsigned char buf[8];                                                 \
        unsigned int lo, hi;                                                  \
        int i, base3;                                                         \
        if (state == 0) { (out) = 0.0f; break; }                              \
        base3 = (int)((char *)(key) - state) & 7;                             \
        for (i = 0; i < 40; i += 5)                                           \
            buf[i / 5] = g_obfStoreA_Metropolis[                              \
                             ((base3 + i) & 7) * 255 + state + 1];            \
        lo = ((unsigned int *)buf)[0] ^ (unsigned int)(key);                  \
        hi = ((unsigned int *)buf)[1] ^ lo;                                   \
        ((unsigned int *)buf)[0] = lo;                                        \
        ((unsigned int *)buf)[1] = hi;                                        \
        (out) = *(float *)&((unsigned int *)buf)[1];   /* read back as FLOAT */\
    } while (0)

/* ==========================================================================
 * uiUpdatePlayerPercentDigits_Metropolis  0x49b2b8  740 bytes / 185 words
 * proposed: name retained == TSV_symbol 0x49b2b8
 * contract: () -> void
 * confidence: high; risks: DIVISION BY ZERO is reachable, see below
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: 1 marker / 2 hidden words (nop pair before the div.s at 0x49b41c)
 *
 * Computes `percent = (int)(a * 100.0f / b)` where a and b are two Store A
 * decodes from the same per-player record -- key at rec+0x2476 (9334) for the
 * numerator and rec+0x2554 (9556) for the denominator -- and drives three digit
 * widgets from it.
 *
 * DIVIDE BY ZERO IS REACHABLE AND UNGUARDED.  Each decode bails out to 0.0f
 * when its state byte is zero, and the denominator's zero is then fed straight
 * into `div.s`.  The result is an infinity, and `trunc.w.s` of an infinity
 * saturates rather than trapping, so this does not crash -- it produces a
 * saturated digit count.  Retail performs no check on either decode.
 *
 * A NULL PLAYER RECORD short-circuits to percent = 0 with the digit registers
 * left at zero, so the display reads "00" rather than being skipped.
 *
 * The three digits are extracted with three `div`/`mfhi` pairs and, notably,
 * the hundreds digit is computed from `percent / 100` and then `% 10` -- so a
 * percent above 999 wraps rather than clamping.
 *
 * THE LAYOUT SHIFTS WITH THE DIGIT COUNT, not with a width measurement: a
 * nonzero hundreds digit moves the ones and tens widgets right (0.52799 and
 * 0.48049) and enables the hundreds widget's container flag; a zero hundreds
 * digit uses 0.51799 and 0.47049 and clears it.  The shared Y is 0.068, or
 * 0.085 when exactly two players are present.
 */
void uiUpdatePlayerPercentDigits_Metropolis(void)
{
    int player = uiGetActiveGroupIndex_Metropolis();
    char *rec = (char *)g_uiPercentPlayerRecord_Metropolis[player];
    float numerator = 0.0f, denominator = 0.0f;
    int percent = 0, ones, tens, hundreds;
    unsigned long texOnes, texTens, texHundreds;
    float rowY;

    if (rec != 0) {
        OBF_DECODE_A_FLOAT(rec + 9334, numerator);
        OBF_DECODE_A_FLOAT(rec + 9556, denominator);
        /* unguarded: denominator may be 0.0f */
        percent = (int)(numerator * 100.0f / denominator);
    }

    ones     = percent % 10;
    tens     = (percent / 10) % 10;
    hundreds = (percent / 100) % 10;

    texOnes     = uiDigitTextureForValue_Metropolis(ones);
    texTens     = uiDigitTextureForValue_Metropolis(tens);
    texHundreds = uiDigitTextureForValue_Metropolis(hundreds);

    vaWidgetSetTexture_Metropolis(0x90003, texOnes);
    vaWidgetSetTexture_Metropolis(0x90004, texTens);
    vaWidgetSetTexture_Metropolis(0x90005, texHundreds);

    rowY = (*g_uiPlayerCountPtr_Metropolis == 2) ? 0.085f : 0.068f;

    if (hundreds != 0) {
        vaWidgetSetPosition_Metropolis(0x90003, 0.52799f, rowY);
        vaWidgetSetPosition_Metropolis(0x90004, 0.48049f, rowY);
        vaWidgetSetFrameContainerFlags_Metropolis(0x90005, 1, 1);
    } else {
        vaWidgetSetPosition_Metropolis(0x90003, 0.51799f, rowY);
        vaWidgetSetPosition_Metropolis(0x90004, 0.47049f, rowY);
        vaWidgetSetFrameContainerFlags_Metropolis(0x90005, 1, 0);
    }
}

/* ==========================================================================
 * uiEnterPlayerPercentHud_Metropolis  0x49b5a0  1312 bytes / 328 words
 * proposed: name retained == TSV_symbol 0x49b5a0
 * contract: (void *menuHandle) -> void
 * confidence: high; risks: three unguarded null stores, see below
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * THE SAME UNGUARDED NULL STORE AS uiEnterPlayerStatusHud, THREE TIMES OVER.
 * For each of the digit widgets 0x90003, 0x90004 and 0x90005 the routine looks
 * the widget up in the current group, calls its vtable +0x10 type predicate
 * against the FRAME class tag at 0x245e80, and then executes
 *
 *     sh $0,74($3)
 *
 * On the not-found path and on the type-check-failed path $3 is zero, so this
 * writes a halfword to absolute address 74.  Retail has no guard.  It is the
 * same idiom, the same offset (+0x4a, the frame field that SetFrameId also
 * clears) and the same defect that batch 36's analysis found in the player
 * status entry point -- six sites across the two functions.
 *
 * A CODEGEN DIFFERENCE INSIDE THE THREE COPIES: the first two guards are plain
 * `beqz` (0x49b914, 0x49b980) and the third is a branch-likely `beqzl`
 * (0x49b9ec) whose delay slot carries the `$3 = 0`.  Same semantics, different
 * encoding, in three blocks that are otherwise instruction-for-instruction
 * identical.  A matcher that normalizes branch-likely away will not see it.
 *
 * THE TWO-PLAYER ARM DOES MORE THAN CHANGE CONSTANTS.  When exactly two players
 * are present it also repositions widgets 0x90002 and 0x90001 from the pair at
 * 0x243750/0x243754; the other arm leaves them wherever the frame-texture setup
 * left them.  So this is not a symmetric "pick one of two layouts" -- one arm
 * has two extra calls.
 *
 * BOTH ARMS ALSO SET THE SHARED DIGIT BASELINE ($f21) that the common tail
 * uses for all three digit widgets: 0.085f on the two-player arm, 0.068f
 * otherwise.  It is assigned inside each arm rather than after the join, so a
 * reading that treats the arms as "layout only" loses the digit row entirely.
 * The same 0.068f / 0.085f pair reappears in uiUpdatePlayerPercentDigits, which
 * recomputes it from the player count rather than reading it back.
 */
void uiEnterPlayerPercentHud_Metropolis(void *menuHandle)
{
    int player = uiGetActiveGroupIndex_Metropolis();
    void *engine, *group, *widget;
    float digitY;
    int i;
    static const int digitIds[3] = { 0x90003, 0x90004, 0x90005 };
    static const unsigned long digitTex[3] = { 0xed1c, 0xed1d, 0xed1e };

    g_uiPercentActiveFlag_Metropolis[player] = 1;
    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */
    memFill32_Metropolis(g_uiPercentScratch_Metropolis, 0, 4);

    uiEnsureFrameWidget30_Metropolis(0x90000);
    uiEnsureFrameWidget48_Metropolis(0x90001);
    uiEnsureFrameWidget48_Metropolis(0x90002);
    uiEnsureFrameWidget54_Metropolis(0x90006);
    uiEnsureFrameWidget54_Metropolis(0x90003);
    uiEnsureFrameWidget54_Metropolis(0x90004);
    uiEnsureFrameWidget54_Metropolis(0x90005);

    vaWidgetSetFrameTexture_Metropolis(0x90002,
        levelGetTextureProviderBase_Metropolis(), 82);
    vaWidgetSetFrameTexture_Metropolis(0x90001,
        levelGetTextureProviderBase_Metropolis(), 83);

    if (*g_uiPlayerCountPtr_Metropolis == 2) {
        digitY = 0.085f;
        vaWidgetSetPosition_Metropolis(0x90002, g_uiPercentTwoPlayerX_Metropolis,
                                       g_uiPercentTwoPlayerY_Metropolis);
        vaWidgetSetPosition_Metropolis(0x90001, g_uiPercentTwoPlayerX_Metropolis,
                                       g_uiPercentTwoPlayerY_Metropolis);
        vaWidgetSetPosition_Metropolis(0x90006, 0.358f, 0.095f);
        vaWidgetSetScale_Metropolis   (0x90006, 0.28f,  0.07f);
    } else {
        digitY = 0.068f;
        vaWidgetSetPosition_Metropolis(0x90006, 0.358f, 0.074f);
        vaWidgetSetScale_Metropolis   (0x90006, 0.28f,  0.048f);
    }

    vaWidgetSetPosition_Metropolis(0x90003, 0.52799f, digitY);
    vaWidgetSetPosition_Metropolis(0x90004, 0.48049f, digitY);
    vaWidgetSetPosition_Metropolis(0x90005, 0.43747f, digitY);

    vaWidgetSetColor_Metropolis(0x90001, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x90002, 0x332299de);
    vaWidgetSetColor_Metropolis(0x90003, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x90004, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x90005, 0x8066ccff);

    vaWidgetSetScale_Metropolis(0x90003, 0.035f, 0.035f);
    vaWidgetSetScale_Metropolis(0x90004, 0.035f, 0.035f);
    vaWidgetSetScale_Metropolis(0x90005, 0.035f, 0.035f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x90003, 0x40, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x90004, 0x40, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x90005, 0x40, 1);

    vaWidgetSetColor_Metropolis(0x90006, 0x3666ccff);
    vaWidgetSetAlignmentFlags_Metropolis(0x90006, 1, 3);

    /* Three copies of set-texture + find + clear +0x4a.  The clear is
     * unguarded; see the header note. */
    for (i = 0; i < 3; i++) {
        vaWidgetSetTexture_Metropolis(digitIds[i], digitTex[i]);
        engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
               ? &g_uiEngineSingleton_Metropolis
               : uiInitEngineState_Metropolis();
        group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
        widget = uiFindWidgetByIdInGroup_Metropolis(group, digitIds[i]);
        if (widget != 0
            && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
                   widget, g_uiFrameWidgetClassTag_Metropolis) == 0)
            widget = 0;
        *(short *)((char *)widget + 74) = 0;      /* UNGUARDED, retail */
    }

    vaAddFrameToContainer_Metropolis(0x90000, 0x90001);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90002);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90006);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90003);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90004);
    vaAddFrameToContainer_Metropolis(0x90000, 0x90005);

    vaSetLayerInActiveGroup_Metropolis(7, 0x90000);
    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiUpdatePlayerPercentDigits_Metropolis();
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}
