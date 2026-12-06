/* Recovered GUI memory-map and player-HUD-bundle constructors (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define VT_BUNDLE_2840  0x245328   /* 0x240000 + 21240 */
#define VT_BUNDLE_2844  0x245310   /* 0x240000 + 21216 */

extern void *guiAnimImageBehaviorCtor_Metropolis(void *o);              /* 0x4c5908 */
extern void *guiHudTextBehaviorCtor_Metropolis(void *o);                /* 0x4c6158 */
extern void *guiHudIconBehaviorCtor_Metropolis(void *o);                /* 0x4c5ee0 */
extern void *guiProgressBarBehaviorCtor_Metropolis(void *o);            /* 0x4c5ba0 */
extern void *guiTextBracketWidgetImagePairCtor_Metropolis(void *o);     /* 0x4c6868 */
extern void *guiTweenTrackClearKeyframes_Metropolis(void *track);       /* 0x4c83e0 */
extern void *guiBehaviorHeaderInit_Metropolis(void *header);            /* 0x4c5250 */
extern void *guiPlayerHudBundleCtor_Metropolis(void *bundle);           /* 0x4c88b8 */

/* guiPlayerHudBundleCtor_Metropolis  0x4c88b8  452 bytes / 113 instructions
 * name     : TSV name retained.
 * contract : (void *bundle) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none -- every call target and offset is read from a `jal`/`addiu` pair.
 *
 * ## THIRTY-EIGHT SUB-OBJECT CONSTRUCTIONS, FOUR TYPES, TWO OF THEM LOOPED
 *
 *   | offsets | type | count |
 *   |---|---|---|
 *   | 0, 60, 120, 320, 380, 580, 640, 1180, 1240, 1300, 1360, 1420, 1576 | anim image | 13 |
 *   | 208, 464 | hud text | 2 |
 *   | 272, 528, 1480, 1528 | hud icon | 4 |
 *   | 700 + n*60, n = 0..7 | anim image | 8 (looped) |
 *   | 1636 + n*48, n = 0..7 | hud icon | 8 (looped) |
 *   | 2024, 2160, 2296, 2432, 2568, 2704 | tween track clear | 6 |
 *   | 2840, 2844 | behaviour header | 2 |
 *
 * The two loops both count **down from 7 to -1**, so eight iterations each -- the same
 * `bne $18,$19` against a register holding -1 as `guiTweenTrackClearKeyframes`. The
 * unlooped calls are written out one by one in retail; both forms appear in the same
 * function, so the compiler did not choose, the source did.
 *
 * ## THREE SUB-OBJECT ADDRESSES ARE PARKED ON THE STACK, NOT IN REGISTERS
 *
 *     addiu $2,$16,2432 / sw $2,4($29)
 *     addiu $2,$16,2840 / sw $2,8($29)
 *     addiu $2,$16,2844 / sw $2,0($29)
 *
 * Six callee-saved registers (`$17`, `$20`-`$23`, `$30`) hold the other six, and the
 * frame spills the overflow. Every one of the nine addresses is computed long before
 * its call -- `+2844` at 0x4c89b8 and used at 0x4c8a38, thirty-two instructions later.
 *
 * ## THE TWO HEADERS GET THEIR DERIVED VTABLES BY OVERWRITE, LIKE THE DESTRUCTORS
 *
 *     jal   0x4c5250           ; writes 0x245358
 *     lw    $4,8($29)
 *     lui   $3,0x24 / addiu $3,$3,21240
 *     sw    $3,2840($16)       ; overwrite with 0x245328
 *
 * Exactly the inverse of `guiBehaviorHeaderDestroyTypeE0`, which installs the derived
 * vtable and lets the base overwrite it. Here the base runs first and the derived
 * value wins. `+2840` and `+2844` are **adjacent words**, each a separate header with
 * its own vtable.
 *
 * ## THE RETURN VALUE IS SET TWO INSTRUCTIONS BEFORE THE LAST STORE
 *
 *     daddu $2,$16,$0
 *     sw    $3,2844($16)
 *
 * `$2` is loaded with `this` at 0x4c8a44 while the final vtable store is still pending
 * at 0x4c8a48. Another `return this` constructor.
 */
void *guiPlayerHudBundleCtor_Metropolis(void *bundle)
{
    char *b = (char *)bundle;
    int n;

    guiAnimImageBehaviorCtor_Metropolis(b + 0);
    guiAnimImageBehaviorCtor_Metropolis(b + 60);
    guiAnimImageBehaviorCtor_Metropolis(b + 120);
    guiHudTextBehaviorCtor_Metropolis(b + 208);
    guiHudIconBehaviorCtor_Metropolis(b + 272);
    guiAnimImageBehaviorCtor_Metropolis(b + 320);
    guiAnimImageBehaviorCtor_Metropolis(b + 380);
    guiHudTextBehaviorCtor_Metropolis(b + 464);
    guiHudIconBehaviorCtor_Metropolis(b + 528);
    guiAnimImageBehaviorCtor_Metropolis(b + 580);
    guiAnimImageBehaviorCtor_Metropolis(b + 640);

    for (n = 0; n < 8; n++) {
        guiAnimImageBehaviorCtor_Metropolis(b + 700 + n * 60);
    }

    guiAnimImageBehaviorCtor_Metropolis(b + 1180);
    guiAnimImageBehaviorCtor_Metropolis(b + 1240);
    guiAnimImageBehaviorCtor_Metropolis(b + 1300);
    guiAnimImageBehaviorCtor_Metropolis(b + 1360);
    guiAnimImageBehaviorCtor_Metropolis(b + 1420);
    guiHudIconBehaviorCtor_Metropolis(b + 1480);
    guiHudIconBehaviorCtor_Metropolis(b + 1528);
    guiAnimImageBehaviorCtor_Metropolis(b + 1576);

    for (n = 0; n < 8; n++) {
        guiHudIconBehaviorCtor_Metropolis(b + 1636 + n * 48);
    }

    guiTweenTrackClearKeyframes_Metropolis(b + 2024);
    guiTweenTrackClearKeyframes_Metropolis(b + 2160);
    guiTweenTrackClearKeyframes_Metropolis(b + 2296);
    guiTweenTrackClearKeyframes_Metropolis(b + 2432);
    guiTweenTrackClearKeyframes_Metropolis(b + 2568);
    guiTweenTrackClearKeyframes_Metropolis(b + 2704);

    guiBehaviorHeaderInit_Metropolis(b + 2840);
    *(unsigned int *)(b + 2840) = VT_BUNDLE_2840;
    guiBehaviorHeaderInit_Metropolis(b + 2844);
    *(unsigned int *)(b + 2844) = VT_BUNDLE_2844;

    return bundle;
}

/* guiMemoryMapCtor_Metropolis  0x4cb2d0  276 bytes / 69 instructions
 * name     : TSV name retained.
 * contract : (void *map) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## 105 PROGRESS BARS, BUILT AS 4 x 26 PLUS ONE
 *
 *     addiu $2,$0,3 / addiu $19,$2,-1        ; outer: 2,1,0,-1 -> FOUR passes
 *     addiu $17,$0,25 / ... bne $17,$20      ; inner: 25..-1  -> TWENTY-SIX passes
 *     addiu $16,$16,60                       ; 26 * 60 = 1560
 *     ... daddu $4,$18,$0                    ; $18 = start + 1560, so the outer loop
 *                                            ; just continues linearly
 *
 * The nesting buys nothing: the outer loop's next start is exactly where the inner
 * loop stopped. 4 x 26 x 60 = 6240 bytes, which is precisely where the next object
 * (`map + 6240`) begins -- and that one gets a **105th** progress-bar constructor call
 * outside both loops.
 *
 * A single 105-iteration loop is semantically identical and cannot match. The nested
 * shape is the tell that the source had a 2-D array.
 *
 * ## THE THREE OBJECT REGIONS LINE UP EXACTLY, WHICH IS THE CROSS-CHECK
 *
 *   | region | offset | stride | count | ends |
 *   |---|---|---|---|---|
 *   | progress bars | 0 | 60 | 104 + 1 | 6300 |
 *   | player HUD bundles | 6304 | 2896 | 4 | 17888 |
 *   | text-bracket widget pairs | 17888 | 560 | 4 + 1 | 20688 |
 *
 * `6304 + 4 * 2896 == 17888` and `17888 + 4 * 560 == 20128`, which is the address the
 * fifth widget-pair call reads back from `0($29)`. Each region's end is the next
 * region's start, computed independently at the top of the function -- so the layout
 * is confirmed by arithmetic, not assumed.
 *
 * The 2896 bundle stride is the same one `guiMemoryMapUpdatePlayerHudBundles` walks,
 * and the 560 widget stride is the one every `map + player * 560 + 17888` expression
 * in this cluster uses. Three functions agree.
 *
 * ## THE FIFTH WIDGET PAIR'S ADDRESS IS COMPUTED FIRST AND SPILLED
 *
 *     addiu $3,$21,20128 / sw $3,0($29)      ; the eighth instruction
 *     ... 55 instructions ...
 *     jal 0x4c6868 / lw $4,0($29)
 *
 * while `$22`, `$23` and `$30` hold the other three region bases across the whole
 * function. `$21` alone holds `map`, and `$2` gets it back at the very end.
 */
void *guiMemoryMapCtor_Metropolis(void *map)
{
    char *m = (char *)map;
    char *p = m;
    int outer, inner;

    for (outer = 0; outer < 4; outer++) {
        for (inner = 0; inner < 26; inner++) {
            guiProgressBarBehaviorCtor_Metropolis(p);
            p += 60;
        }
    }
    guiProgressBarBehaviorCtor_Metropolis(m + 6240);

    p = m + 6304;
    for (outer = 0; outer < 4; outer++) {
        guiPlayerHudBundleCtor_Metropolis(p);
        p += 2896;
    }

    p = m + 17888;
    for (outer = 0; outer < 4; outer++) {
        guiTextBracketWidgetImagePairCtor_Metropolis(p);
        p += 560;
    }
    guiTextBracketWidgetImagePairCtor_Metropolis(m + 20128);

    return map;
}
