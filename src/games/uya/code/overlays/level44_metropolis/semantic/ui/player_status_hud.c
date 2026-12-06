/* Player-status HUD: weapon meter refresh and per-frame update
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * THE OBFUSCATION STORES REACH INTO THE ui CLUSTER TOO.
 *
 * uiRefreshPlayerStatusWeaponMeter contains two of the decodes catalogued in
 * TASK13_HANDOFF section 8.1, and both match their published parameters
 * exactly -- this is the first time they have turned up outside gui/hud:
 *
 *   Store B  base 0x3a1200  stride 209 (built with `mult`)        step 3
 *   Store E  base 0x3b9b40  stride 129 (built with `sll 7`+`addu`) step 3
 *
 * Both carry the divide layer.  The shape is identical to the one Task 18
 * documented in matchHudUpdateTeamStatusAndTimer and
 * guiPlayerHudBundleUpdateMissionDef:
 *
 *   1. bail out if the state byte at the key address is zero
 *   2. eight iterations, index `(keyLow3 + i) & 7` with i stepping by 3,
 *      reading `base + state + 1 + index*stride` one byte at a time
 *   3. XOR the assembled low word with the KEY ADDRESS ITSELF, then XOR the
 *      high word with that result
 *   4. divide layer: quotient of `(v>>16)` by `((v ^ (v>>16)) << 16) + 1`
 *   5. read the quotient back -- HERE AS A HALFWORD (`lhu`) in both decodes
 *
 * Task 18 recorded three different read-back widths across four decodes in two
 * functions, so the width is per-site and a fixed-width helper would get some
 * of them wrong.  Both sites here are halfword; that is an observation about
 * these two, not a rule.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern const char *vaUiMsgStringFunc_Metropolis(int id);                    /* 0x45b988 */
extern void vaWidgetSetText_Metropolis(int widgetId, const char *text);     /* 0x4d58e0 */
extern void vaWidgetSetFrameTextureHandle_Metropolis(int widgetId, float h); /* 0x4d53d0 */
extern void vaWidgetSetScale_Metropolis(int widgetId, float x, float y);    /* 0x4d5d40 */
extern void vaWidgetSetVisible_Metropolis(int widgetId, int visible);       /* 0x4d5768 */
extern void vaWidgetSetColor_Metropolis(int widgetId, unsigned int color);  /* 0x4d59c0 */
extern void vaWidgetSetFrameContainerFlags_Metropolis(int widgetId, int mask, int on); /* 0x4d54a8 */
extern int  uiGetActiveGroupIndex_Metropolis(void);                         /* 0x4d5e90 */
extern void vaFastDecTimeInt_Metropolis(int *counter);                      /* 0x451b78 */

extern int  *g_uiPlayerCountPtr_Metropolis;          /* 0x2412a0 */
extern unsigned char g_obfStoreB_Metropolis[];       /* 0x3a1200 */
extern unsigned char g_obfStoreE_Metropolis[];       /* 0x3b9b40 */

/* $gp-addressed per-player tables used by the update path. */
extern int  g_uiStatusAlertTimer_Metropolis[4];      /* 0x243788, decremented */
extern unsigned char g_uiStatusEnteredFlag_Metropolis[4]; /* 0x243798, byte per player */
extern float g_uiStatusMeterScaleY_Metropolis[4];    /* 0x243800 */
extern int  g_uiStatusSecondaryState_Metropolis[4];  /* 0x243810 */
extern int  g_uiStatusPrimaryState_Metropolis[4];    /* 0x243820 */
extern unsigned char g_uiStatusGroupAltMode_Metropolis[]; /* 0x2437d0, indexed by GROUP */
extern float g_uiStatusAmmoScaleX_Metropolis[4];     /* 0x2437d8 */
extern unsigned int g_uiStatusAmmoColor_Metropolis[4]; /* 0x2437e8 */

/* --- additionally used by uiEnterPlayerStatusHud ------------------------ */
extern void  uiMenuLifecycleNoop_Metropolis(int arg);                      /* 0x4d4e70, EMPTY SHIM */
extern void  memFill32_Metropolis(void *dst, int value, int bytes);        /* 0x451c90 */
extern void  uiEnsureFrameWidget30_Metropolis(int id);                     /* 0x49bf58 */
extern void  uiEnsureFrameWidget48_Metropolis(int id);                     /* 0x49c0c0 */
extern void  uiEnsureFrameWidget54_Metropolis(int id);                     /* 0x49c228 */
extern int   uiEnsureTextWidget64_Metropolis(int id);                      /* 0x49dec8 */
extern void *levelGetTextureProviderBase_Metropolis(void);                 /* 0x45b3e8 */
extern void  vaWidgetSetFrameTexture_Metropolis(int id, void *base, int frame); /* 0x4d5c50 */
extern void  vaWidgetSetPosition_Metropolis(int id, float x, float y);     /* 0x4d4e78 */
extern void  vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);   /* 0x4d5598 */
extern void  vaWidgetSetTexture_Metropolis(int id, unsigned long texture); /* 0x4d5a98 */
extern void  vaCreateWidgetRectangle_Metropolis(int id, unsigned int color, int flags,
                                                float x, float y, float w, float h);
                                                                           /* 0x4d6970 */
extern void  vaCreateWidgetFrameContainer_Metropolis(int id);              /* 0x4d6c88 */
extern void  vaAddFrameToContainer_Metropolis(int parent, int a);          /* 0x4d60d8 */
extern void  vaAddTwoFramesToContainer_Metropolis(int parent, int a, int b);   /* 0x4d6350 */
extern void  vaAddThreeFramesToContainer_Metropolis(int parent, int a, int b, int c);
                                                                           /* 0x4d63a0 */
extern void  vaAddFiveFramesToContainer_Metropolis(int parent, int a, int b, int c,
                                                   int d, int e);          /* 0x4d6410 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  uiSetMenuHandleState_Metropolis(void *handle, int state);     /* 0x4d4a28 */
extern void  uiApplyPlayerStatusBaseLayout_Metropolis(void);               /* 0x49fa20 */
extern void  uiApplyPlayerStatusExpandedLayout_Metropolis(void);           /* 0x49feb0 */
extern void  metropolisRecoveredDirectCall_0049ef38(int a, int b, int c, int d);
extern void *uiInitEngineState_Metropolis(void);                           /* 0x4d4628 */
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);       /* 0x4d4820 */
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int id);      /* 0x4d3de0 */

extern void *g_uiEngineSingleton_Metropolis;             /* 0x2493d0; state pointer at +4 */
extern int   g_uiFrameWidgetClassTag_Metropolis;         /* 0x245e80, gp-8896 */
extern unsigned char g_uiStatusHudActive_Metropolis[];   /* 0x2437a0, gp-18848, byte per player */
extern unsigned char g_uiStatusPlayerRecord_Metropolis[];/* 0x2b1f40, 24 bytes per player */
extern float g_uiStatusPlateFrameHandle_Metropolis;      /* 0x2437f8, gp-18760 */
extern float g_uiStatusTickSpacing_Metropolis;           /* 0x243830, gp-18704 */

/* Decode a Store B / Store E record.  `key` is the address of the state byte;
 * retail XORs the assembled word with that ADDRESS, so the decode is
 * position-dependent and cannot be lifted to a different location. */
#define OBF_DECODE(store, key, stride, out)                                   \
    do {                                                                      \
        unsigned char state = *(unsigned char *)(key);                        \
        unsigned char buf[8];                                                 \
        unsigned int lo, hi, q;                                               \
        int i, base3 = (int)((char *)(key) - state) & 7;                      \
        if (state == 0) { (out) = 0; break; }                                 \
        for (i = 0; i < 24; i += 3)                                           \
            buf[i / 3] = (store)[((base3 + i) & 7) * (stride) + state + 1];   \
        lo = ((unsigned int *)buf)[0] ^ (unsigned int)(key);                  \
        hi = ((unsigned int *)buf)[1] ^ lo;                                   \
        ((unsigned int *)buf)[0] = lo;                                        \
        q = (hi >> 16) / ((((hi ^ (hi >> 16)) << 16) + 1));                    \
        ((unsigned int *)buf)[1] = q;                                         \
        (out) = *(unsigned short *)&((unsigned int *)buf)[1];                 \
    } while (0)

/* ==========================================================================
 * uiRefreshPlayerStatusWeaponMeter_Metropolis  0x49f568  548 bytes / 137 words
 * proposed: name retained == TSV_symbol 0x49f568
 * contract: (int weaponIndex, void *playerRecord) -> void
 * confidence: high on the decode mechanics and the branch structure;
 *             MEDIUM on the two message ids' meaning (6328/6329 not resolved)
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Two decodes, used for two different purposes:
 *
 *   rec + 0x1a41 (6721)              Store B  -> a BITMASK; bit `weaponIndex`
 *                                    decides which of two strings to show
 *   rec + weaponIndex + 0x1a62 (6754) Store E -> an AMMO LEVEL 0..3, divided
 *                                    by 3.0f and clamped to [0,1] to become a
 *                                    frame-texture handle
 *
 * THE BIT TEST USES `srav`, A VARIABLE ARITHMETIC SHIFT, on a value that was
 * sign-extended from a halfword.  For weaponIndex >= 16 the sign bit
 * replicates, so a set high bit makes every out-of-range index report "set".
 * Retail does not bound the index.  Task 18 recorded the same unguarded `srav`
 * on the same +6721 decode in matchHudUpdateTeamStatusAndTimer -- same field,
 * same hazard, two clusters.
 *
 * The two branches are NOT symmetric.  The set path shows message 6329 and
 * hard-codes the frame handle to 1.0f, returning immediately.  The clear path
 * shows message 6328 and then runs the second decode to compute a fractional
 * handle.  So a weapon whose bit is set never consults its ammo level.
 *
 * The clamp pair is two branch-likely instructions (`bc1tl` at 0x49f74c and
 * 0x49f764) whose delay slots hold the clamping `mov.s`.  Read as ordinary
 * branches the clamps still land correctly here, because the fall-through
 * target is the next instruction either way -- but the annulment is real and
 * the moves must not be hoisted.
 */
void uiRefreshPlayerStatusWeaponMeter_Metropolis(int weaponIndex, void *playerRecord)
{
    char *rec = (char *)playerRecord;
    short mask, ammo;
    float handle;

    OBF_DECODE(g_obfStoreB_Metropolis, rec + 6721, 209, mask);

    /* srav on a sign-extended short: unguarded for weaponIndex >= 16 */
    if ((mask >> weaponIndex) & 1) {
        vaWidgetSetText_Metropolis(0x2000a, vaUiMsgStringFunc_Metropolis(6329));
        vaWidgetSetFrameTextureHandle_Metropolis(0x20009, 1.0f);
        return;
    }

    vaWidgetSetText_Metropolis(0x2000a, vaUiMsgStringFunc_Metropolis(6328));

    OBF_DECODE(g_obfStoreE_Metropolis, rec + weaponIndex + 6754, 129, ammo);

    handle = (float)ammo / 3.0f;
    if (1.0f < handle) handle = 1.0f;
    if (handle < 0.0f) handle = 0.0f;
    vaWidgetSetFrameTextureHandle_Metropolis(0x20009, handle);
}

/* ==========================================================================
 * uiUpdatePlayerStatusHud_Metropolis  0x49eb08  564 bytes / 141 words
 * proposed: name retained == TSV_symbol 0x49eb08
 * contract: () -> void
 * confidence: high; risks: the active group index is used unchecked as a byte
 *             array index, and every per-player table is indexed by it too
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Everything is keyed off uiGetActiveGroupIndex, which the gameplay HUD entry
 * path sets to the PLAYER INDEX -- so "group" and "player" are the same number
 * here, and the routine reads eight different $gp tables with it:
 *
 *   0x243820 primary state   0x243810 secondary state  0x243800 meter scale Y
 *   0x2437e8 ammo colour     0x2437d8 ammo scale X     0x243788 alert timer
 *   0x2437d0 alt-mode byte   0x243798 entered flag
 *
 * TWO TIMERS ARE DECREMENTED THROUGH THE SAME HELPER but only one of them
 * gates anything: vaFastDecTimeInt is called on the primary state, and again
 * on the secondary state, and only the secondary's post-decrement value
 * selects the meter branch.  The primary's result is read before the call, not
 * after, so the decrement it performs affects the NEXT frame's test.
 *
 * THE MULTIPLIER IS PICKED BY PLAYER COUNT, not by group: 1 player -> 0.234f,
 * 2 players -> 0.45f, anything else -> 0.332f.  Note the ordering -- the two-
 * player value is the LARGEST of the three, so the meter is not simply
 * shrinking as players are added.
 *
 * The alt-mode byte at 0x2437d0 swaps which of two widgets gets frame-container
 * flag 1: set means 0x2000b on and 0x20005 off, clear means the reverse.  Both
 * arms then fall into a shared tail that decrements the alert timer in place.
 *
 * `beqzl` at 0x49eb70 is branch-likely -- its delay slot builds the widget id
 * for the not-taken path, so on the taken path that id is never formed.
 */
void uiUpdatePlayerStatusHud_Metropolis(void)
{
    int player = uiGetActiveGroupIndex_Metropolis();
    float mult;

    vaFastDecTimeInt_Metropolis(&g_uiStatusPrimaryState_Metropolis[player]);
    if (g_uiStatusPrimaryState_Metropolis[player] == 0) {
        vaWidgetSetVisible_Metropolis(0x20019, 0);
        vaWidgetSetVisible_Metropolis(0x2001a, 0);
    }

    if (g_uiStatusSecondaryState_Metropolis[player] != 0) {
        vaFastDecTimeInt_Metropolis(&g_uiStatusSecondaryState_Metropolis[player]);
        if (*g_uiPlayerCountPtr_Metropolis == 1)      mult = 0.234f;
        else if (*g_uiPlayerCountPtr_Metropolis == 2) mult = 0.45f;
        else                                          mult = 0.332f;
        vaWidgetSetScale_Metropolis(0x2000f, 0.024f,
                                    mult * g_uiStatusMeterScaleY_Metropolis[player]);
        vaWidgetSetVisible_Metropolis(0x2000c, 1);
    } else {
        vaWidgetSetVisible_Metropolis(0x2000c, 0);
    }

    if (g_uiStatusAlertTimer_Metropolis[player] != 0) {
        if (g_uiStatusGroupAltMode_Metropolis[uiGetActiveGroupIndex_Metropolis()]) {
            vaWidgetSetFrameContainerFlags_Metropolis(0x2000b, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20005, 1, 0);
            vaWidgetSetColor_Metropolis(0x2000b, g_uiStatusAmmoColor_Metropolis[player]);
            vaWidgetSetScale_Metropolis(0x2000b,
                                        g_uiStatusAmmoScaleX_Metropolis[player] * 0.19f,
                                        0.04f);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(0x2000b, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20005, 1, 1);
        }
        g_uiStatusAlertTimer_Metropolis[player] =
            g_uiStatusAlertTimer_Metropolis[player] - 1;
    } else {
        vaWidgetSetVisible_Metropolis(0x20001, 0);
        g_uiStatusEnteredFlag_Metropolis[player] = 1;
    }
}

/* ==========================================================================
 * uiEnterPlayerStatusHud_Metropolis  0x49e030  2772 bytes / 693 words
 * proposed: name retained == TSV_symbol 0x49e030
 * contract: (void *menuHandle) -> void
 * confidence: high; risks: THREE unguarded null stores, see below
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 693 of 693 words)
 *
 * ## SPLIT ADDRESSING INSIDE ONE FOUR-BYTE ARRAY
 *
 * The tail clears g_uiStatusGroupAltMode with element 0 reached gp-relative and
 * elements 1..3 reached through `lui`, in four consecutive instructions:
 *
 *     49ea70:  sb $0,-18800($28)                 ; gp - 18800 == 0x2437d0
 *     49ea78:  lui $1,0x24 / sb $0,14289($1)     ; 0x2437d1
 *     49ea80:  lui $1,0x24 / sb $0,14290($1)     ; 0x2437d2
 *     49ea88:  lui $1,0x24 / sb $0,14291($1)     ; 0x2437d3
 *
 * Four consecutive bytes of one array, two addressing modes.  Third
 * split-addressing sighting this session and the tightest -- there is no room
 * here to argue these are distinct symbols.
 *
 * ## THREE UNGUARDED NULL STORES
 *
 * The find-and-clear idiom at 0x49e1a8 / 0x49e230 / 0x49e2b0 (widgets 0x20006,
 * 0x20007, 0x20008) ends in `sh $0,74($3)`.  `$3` is zeroed both by the
 * `beqzl $16` delay slot when the widget is absent and by the fall-through when
 * the FRAME class predicate rejects it, so the halfword store lands on absolute
 * address 74 on either failure path.  Retail; transcribed.
 *
 * ## `$f24` IS NOT AN UNINITIALIZED READ
 *
 * It is set to 1.2307692 at 0x49e388 and overwritten with 1.3461538 at 0x49e968
 * only when `playerCount == 2`.  Both writes exist; the first is easy to miss
 * because it sits in the middle of unrelated text-widget setup, twenty
 * instructions from any use.
 *
 * ## THE TICK LOOP ALTERNATES PARENTS BY PARITY
 *
 * Seventeen rectangles 0x2001b..0x2002b, each parented to `0x20019 + (i & 1)`.
 * The x is `0.5 - (4.0 - i*0.5) * S` with `S = g_uiStatusTickSpacing`, and the
 * height is `S * $f24` -- the only use of the player-count-dependent scale.
 *
 * ## TWO PLAYERS NEVER REACH THE BASE LAYOUT
 *
 * `playerCount == 2` calls uiApplyPlayerStatusExpandedLayout and jumps past
 * uiApplyPlayerStatusBaseLayout entirely; the base layout then splits solo
 * versus multi internally.  Both entry points take no arguments -- `$4` still
 * holds the 6 left over from vaSetLayerInActiveGroup at the call site.
 */
void uiEnterPlayerStatusHud_Metropolis(void *menuHandle)
{
    void *engine, *group, *widget, *w;
    float tickAspect, x;
    int player, i;

    player = uiGetActiveGroupIndex_Metropolis();
    g_uiStatusHudActive_Metropolis[player] = 1;
    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */
    memFill32_Metropolis(g_uiStatusPlayerRecord_Metropolis + player * 24, 0, 24);

    uiEnsureFrameWidget30_Metropolis(0x20000);
    uiEnsureFrameWidget30_Metropolis(0x20001);
    uiEnsureFrameWidget30_Metropolis(0x20002);

    uiEnsureFrameWidget48_Metropolis(0x20003);
    vaWidgetSetFrameTexture_Metropolis(0x20003,
        levelGetTextureProviderBase_Metropolis(), 32);
    vaWidgetSetColor_Metropolis(0x20003, 0x331465b7);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20003,
        g_uiStatusPlateFrameHandle_Metropolis);

    uiEnsureFrameWidget48_Metropolis(0x20004);
    vaWidgetSetFrameTexture_Metropolis(0x20004,
        levelGetTextureProviderBase_Metropolis(), 31);
    vaWidgetSetColor_Metropolis(0x20004, 0x332299de);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20004,
        g_uiStatusPlateFrameHandle_Metropolis);
    vaAddTwoFramesToContainer_Metropolis(0x20002, 0x20003, 0x20004);

    /* Three copies of find-and-clear.  UNGUARDED on both failure paths. */
    uiEnsureFrameWidget54_Metropolis(0x20006);
    vaWidgetSetColor_Metropolis(0x20006, 0x706ec8ff);
    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x20006);
    w = 0;
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) != 0)
        w = widget;
    *(short *)((char *)w + 74) = 0;                        /* UNGUARDED */

    uiEnsureFrameWidget54_Metropolis(0x20007);
    vaWidgetSetColor_Metropolis(0x20007, 0x506ec8ff);
    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x20007);
    w = 0;
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) != 0)
        w = widget;
    *(short *)((char *)w + 74) = 0;                        /* UNGUARDED */

    uiEnsureFrameWidget54_Metropolis(0x20008);
    vaWidgetSetColor_Metropolis(0x20008, 0x306ec8ff);
    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x20008);
    w = 0;
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) != 0)
        w = widget;
    *(short *)((char *)w + 74) = 0;                        /* UNGUARDED */

    uiEnsureTextWidget64_Metropolis(0x20005);
    vaWidgetSetColor_Metropolis         (0x20005, 0x7075d5ff);
    vaWidgetSetAlignmentFlags_Metropolis(0x20005, 2, 1);
    vaWidgetSetText_Metropolis(0x20005,
        (const char *)(g_uiStatusPlayerRecord_Metropolis + player * 24));
    vaWidgetSetFrameContainerFlags_Metropolis(0x20005, 64, 1);

    uiEnsureTextWidget64_Metropolis(0x2000a);
    vaWidgetSetColor_Metropolis(0x2000a, 0x8066ccff);
    vaWidgetSetText_Metropolis (0x2000a, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x2000a, 64, 1);
    vaAddFiveFramesToContainer_Metropolis(0x20002, 0x20006, 0x20007, 0x20008,
                                          0x20005, 0x2000a);

    uiEnsureFrameWidget48_Metropolis(0x20009);
    vaWidgetSetColor_Metropolis(0x20009, 0x706ec8ff);
    vaWidgetSetFrameTexture_Metropolis(0x20009,
        levelGetTextureProviderBase_Metropolis(), 111);
    uiEnsureFrameWidget54_Metropolis(0x2000b);
    vaWidgetSetColor_Metropolis         (0x2000b, 0x332299de);
    vaWidgetSetAlignmentFlags_Metropolis(0x2000b, 1, 3);
    vaWidgetSetVisible_Metropolis       (0x2000b, 0);
    vaAddTwoFramesToContainer_Metropolis(0x20002, 0x20009, 0x2000b);

    uiEnsureFrameWidget48_Metropolis(0x20011);
    vaWidgetSetFrameTexture_Metropolis(0x20011,
        levelGetTextureProviderBase_Metropolis(), 79);
    vaWidgetSetColor_Metropolis(0x20011, 0x331465b7);
    uiEnsureFrameWidget48_Metropolis(0x20010);
    vaWidgetSetFrameTexture_Metropolis(0x20010,
        levelGetTextureProviderBase_Metropolis(), 78);
    vaWidgetSetColor_Metropolis(0x20010, 0x332299de);
    vaCreateWidgetRectangle_Metropolis(0x20012, 0x332299de, 0,
                                       0.074f, 0.224f, 0.05f, 0.005f);
    vaAddThreeFramesToContainer_Metropolis(0x20002, 0x20011, 0x20010, 0x20012);
    vaAddFrameToContainer_Metropolis(0x20001, 0x20002);

    uiEnsureFrameWidget30_Metropolis(0x20013);

    uiEnsureFrameWidget48_Metropolis(0x20014);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20014, 1, 0);
    vaWidgetSetFrameTexture_Metropolis(0x20014,
        levelGetTextureProviderBase_Metropolis(), 47);
    vaWidgetSetColor_Metropolis   (0x20014, 0x332299de);
    vaWidgetSetPosition_Metropolis(0x20014, 0.1f, 0.88f);
    vaWidgetSetScale_Metropolis   (0x20014, -1.2f, 1.2f);

    uiEnsureFrameWidget48_Metropolis(0x20015);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20015, 1, 0);
    vaWidgetSetFrameTexture_Metropolis(0x20015,
        levelGetTextureProviderBase_Metropolis(), 48);
    vaWidgetSetColor_Metropolis   (0x20015, 0x331465b7);
    vaWidgetSetPosition_Metropolis(0x20015, 0.1f, 0.88f);
    vaWidgetSetScale_Metropolis   (0x20015, -1.2f, 1.2f);
    vaAddTwoFramesToContainer_Metropolis(0x20013, 0x20015, 0x20014);

    vaCreateWidgetRectangle_Metropolis(0x20016, 0x706ec8ff, 0,
                                       0.1f, 0.876f, 0.1f, 0.12f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20016, 1, 0);
    vaCreateWidgetRectangle_Metropolis(0x20017, 0x8000ff00, 0,
                                       0.1f, 0.866f, 0.03f, 0.03f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20017, 1, 0);
    vaWidgetSetTexture_Metropolis(0x20017, 0xed35);
    vaCreateWidgetRectangle_Metropolis(0x20018, 0x8000ff00, 0,
                                       0.075f, 0.085f, 0.025f, 0.025f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x20018, 1, 0);
    vaWidgetSetTexture_Metropolis(0x20018, 0xed35);
    vaAddThreeFramesToContainer_Metropolis(0x20013, 0x20016, 0x20017, 0x20018);
    vaAddFrameToContainer_Metropolis(0x20001, 0x20013);
    vaAddFrameToContainer_Metropolis(0x20000, 0x20001);

    vaCreateWidgetFrameContainer_Metropolis(0x2000c);
    uiEnsureFrameWidget48_Metropolis(0x2000e);
    vaWidgetSetFrameTexture_Metropolis(0x2000e,
        levelGetTextureProviderBase_Metropolis(), 16);
    vaWidgetSetColor_Metropolis(0x2000e, 0x331465b7);
    uiEnsureFrameWidget48_Metropolis(0x2000d);
    vaWidgetSetFrameTexture_Metropolis(0x2000d,
        levelGetTextureProviderBase_Metropolis(), 17);
    vaWidgetSetColor_Metropolis(0x2000d, 0x332299de);
    uiEnsureFrameWidget54_Metropolis(0x2000f);
    vaWidgetSetColor_Metropolis         (0x2000f, 0x8066ccff);
    vaWidgetSetAlignmentFlags_Metropolis(0x2000f, 3, 2);
    vaWidgetSetScale_Metropolis         (0x2000f, 0.0f, 0.0f);
    vaAddThreeFramesToContainer_Metropolis(0x2000c, 0x2000e, 0x2000d, 0x2000f);
    vaWidgetSetVisible_Metropolis(0x2000c, 0);
    vaAddFrameToContainer_Metropolis(0x20000, 0x2000c);

    vaCreateWidgetFrameContainer_Metropolis(0x20019);
    vaCreateWidgetFrameContainer_Metropolis(0x2001a);

    /* Set to 1.2307692 far above; two players override it here. */
    tickAspect = (*g_uiPlayerCountPtr_Metropolis == 2) ? 1.3461538f
                                                       : 1.2307692f;

    /* Seventeen ticks, parents alternating by parity. */
    for (i = 0; i < 17; i++) {
        x = 0.5f - (4.0f - (float)i * 0.5f) * g_uiStatusTickSpacing_Metropolis;
        vaCreateWidgetRectangle_Metropolis(0x2001b + i, 0x706ec8ff, 0,
            x, 0.5f,
            g_uiStatusTickSpacing_Metropolis,
            g_uiStatusTickSpacing_Metropolis * tickAspect);
        vaAddFrameToContainer_Metropolis(0x20019 + (i & 1), 0x2001b + i);
    }

    vaWidgetSetVisible_Metropolis(0x20019, 0);
    vaWidgetSetVisible_Metropolis(0x2001a, 0);
    vaAddTwoFramesToContainer_Metropolis(0x20000, 0x20019, 0x2001a);
    vaSetLayerInActiveGroup_Metropolis(6, 0x20000);

    /* Two players never reach the base layout. */
    if (*g_uiPlayerCountPtr_Metropolis == 2)
        uiApplyPlayerStatusExpandedLayout_Metropolis();
    else
        uiApplyPlayerStatusBaseLayout_Metropolis();

    /* One array, two addressing modes; see the header. */
    g_uiStatusGroupAltMode_Metropolis[0] = 0;
    g_uiStatusGroupAltMode_Metropolis[1] = 0;
    g_uiStatusGroupAltMode_Metropolis[2] = 0;
    g_uiStatusGroupAltMode_Metropolis[3] = 0;

    metropolisRecoveredDirectCall_0049ef38(0, 0, 0, -1);
    metropolisRecoveredDirectCall_0049ef38(0, 0, 1, -1);
    metropolisRecoveredDirectCall_0049ef38(0, 0, 2, -1);

    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}
