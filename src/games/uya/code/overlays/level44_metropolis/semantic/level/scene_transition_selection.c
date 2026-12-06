/* Level visited-state, scene-load callback, and transition-case helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_levelVisitedBytes_Metropolis[];                 /* 0x241530 */
extern int g_levelRecentVisitedList_Metropolis[60];                    /* 0x1a5180 */
extern unsigned int g_levelVisitedMap_Metropolis[];                    /* 0x1a4cd0 */
extern int g_levelSelectedTransitionCase_Metropolis;                   /* 0x244000 */
extern unsigned char g_levelAlternateTransitionEnabled_Metropolis;     /* 0x24158c */
extern int g_modeCurrentGameplayMode_Metropolis;                       /* 0x2412a8 */
extern short g_levelSceneLoadFrame_Metropolis;                         /* 0x1fc4e2 */
extern int g_levelEntryFrameCounter_Metropolis;                        /* 0x2412ac */
extern unsigned int g_levelHeaderFlags_Metropolis;
extern int (*g_levelSceneLoadPrimaryCallback_Metropolis)(void);        /* 0x245998 */
extern void (*g_levelSceneLoadSecondaryCallback_Metropolis)(int ready); /* 0x24599c */
extern unsigned int g_gsLoadingTextureBase_Metropolis;                 /* 0x1fc5d8 */

extern void vaUpdateParts_Metropolis(void);
extern void gfxBeginDynamicModelPass_Metropolis(void);
extern void gfxUpdateAndDrawDynamicModels_Metropolis(void);
extern void gfxFlushDynamicModelPass_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern int levelGetLoadedSceneId_Metropolis(void);
extern int levelGetPreviousSceneId_Metropolis(void);
int levelTrySelectTransitionCase_Metropolis(
    int loadedScene, int previousScene, unsigned int caseId);

/* levelMarkVisitedAndRemember  38 instructions
 * contract : (levelIndex) -> void; on the first byte-visit, runs a dead counter loop, marks the byte, and appends eligible levels to the compact nonzero history
 * confidence: high -- byte gate/store, exact dead-loop bounds, signed level/type gates, sixty-word count, and append address are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : levelIndex is unchecked for the byte table; a history with all sixty words nonzero writes entry sixty past the declared array
 *
 * Retail's empty counter starts at one, tests values one through sixty, and
 * exits at 61. Its result is dead but the loop is a real byte-level artefact.
 */
void levelMarkVisitedAndRemember_Metropolis(int levelIndex)
{
    if (g_levelVisitedBytes_Metropolis[levelIndex] == 0) {
        int deadCounter = 1;
        int count = 0;
        int i;
        for (;;) {
            int repeat = deadCounter < 60;
            ++deadCounter;
            if (!repeat) break;
        }
        g_levelVisitedBytes_Metropolis[levelIndex] = 1;
        if (levelIndex < 30 && levelIndex != 24) {
            for (i = 0; i < 60; ++i)
                if (g_levelRecentVisitedList_Metropolis[i] != 0)
                    ++count;
            g_levelRecentVisitedList_Metropolis[count] = levelIndex;
        }
    }
}

/* levelTickSceneLoadCallbacks  38 instructions
 * contract : (postLoadReady) -> primaryResult; enters gameplay mode six, increments the load halfword, invokes mandatory/optional callbacks around conditional particle update, and advances the entry frame counter
 * confidence: high -- mode store, unsigned-halfword increment, callback ABIs/results, header bit, call order, null gate, and final counter are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the primary callback is called without a null check
 */
int levelTickSceneLoadCallbacks_Metropolis(int postLoadReady)
{
    int result;
    g_modeCurrentGameplayMode_Metropolis = 6;
    g_levelSceneLoadFrame_Metropolis =
        (short)((unsigned short)g_levelSceneLoadFrame_Metropolis + 1);
    result = g_levelSceneLoadPrimaryCallback_Metropolis();
    if ((g_levelHeaderFlags_Metropolis & 0x10) != 0)
        vaUpdateParts_Metropolis();
    if (g_levelSceneLoadSecondaryCallback_Metropolis != 0)
        g_levelSceneLoadSecondaryCallback_Metropolis(postLoadReady);
    ++g_levelEntryFrameCounter_Metropolis;
    return result;
}

/* levelRenderLoadingDynamicModels  22 instructions
 * contract : () -> void; runs the dynamic-model pass, restores GS test state, and selects the loading texture base
 * confidence: high -- three pass calls, two GS register/value pairs, signed base shift, and order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelRenderLoadingDynamicModels_Metropolis(void)
{
    gfxBeginDynamicModelPass_Metropolis();
    gfxUpdateAndDrawDynamicModels_Metropolis();
    gfxFlushDynamicModelPass_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
    vaVU0_addGSRegister_Metropolis(
        0x4E, (unsigned int)((int)g_gsLoadingTextureBase_Metropolis >> 13) |
                  0x1000000u);
}

/* levelTrySelectTransitionCase  43 instructions
 * contract : (loadedScene,previousScene,caseId) -> bool; matches optional scene ids, rejects visited cases, and stores the first eligible case
 * confidence: high -- -1 wildcards, getter order, early returns, overlapping visited-map address/bit, selection store, and normalized result are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int levelTrySelectTransitionCase_Metropolis(
    int loadedScene, int previousScene, unsigned int caseId)
{
    unsigned int *word;
    if (loadedScene != -1 && levelGetLoadedSceneId_Metropolis() != loadedScene)
        return 0;
    if (previousScene != -1 &&
        levelGetPreviousSceneId_Metropolis() != previousScene)
        return 0;

    word = (unsigned int *)((unsigned char *)g_levelVisitedMap_Metropolis +
                            (caseId & ~3u));
    if ((*word & (1u << (caseId & 31))) != 0)
        return 0;
    g_levelSelectedTransitionCase_Metropolis = (int)caseId;
    return 1;
}

/* levelSelectDefaultTransitionCase  42 instructions
 * contract : () -> void; selects the first unvisited scene-pair case from a fixed short-circuit priority chain
 * confidence: exact -- six argument triples, wildcard positions, case ids, byte gate, and early-return order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelSelectDefaultTransitionCase_Metropolis(void)
{
    if (levelTrySelectTransitionCase_Metropolis(28, 8, 0)) return;
    if (levelTrySelectTransitionCase_Metropolis(8, 8, 0)) return;
    if (levelTrySelectTransitionCase_Metropolis(8, 27, 0)) return;
    if (levelTrySelectTransitionCase_Metropolis(8, 28, 0)) return;
    if (levelTrySelectTransitionCase_Metropolis(-1, 8, 17)) return;
    if (g_levelAlternateTransitionEnabled_Metropolis != 0)
        (void)levelTrySelectTransitionCase_Metropolis(8, -1, 18);
}
