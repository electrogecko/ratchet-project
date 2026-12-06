/* Mode-change prompt selector and phase reset helpers (Task 17, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_uiModeChangePromptAction_Metropolis; /* %gp_rel -17952, 0x243b20 */
extern int g_uiModeChangePromptPhase_Metropolis;  /* %gp_rel -17948, 0x243b24 */
extern int g_uiModeChangeSaveTimer_Metropolis;    /* 0x243b2c */
extern int g_uiModeChangeConfirmTimer_Metropolis; /* 0x243b30 */
extern unsigned char g_uiModeChangeDirty_Metropolis; /* 0x2484f0 */
extern void (*g_uiModeChangeStackedCallback_Metropolis)(void); /* 0x248ca0 */
extern int g_currentModeId_Metropolis; /* 0x240578 */
extern unsigned char g_uiConfirmAcceptCallback_Metropolis[]; /* code 0x4a7578 */
extern unsigned char g_uiConfirmFinishCallback_Metropolis[]; /* code 0x4a75a0 */
extern unsigned char g_uiTimedConfirmFinishCallback_Metropolis[]; /* code 0x4a75a8 */
extern void saveBufferStartDirtyWriteIfNeeded_Metropolis(void);
extern void modeOverlayFlagDirtyPrompt_Metropolis(void);
extern void modeOverlayRequestAsyncSavePrompt_Metropolis(void *,int,void *);
extern void modeOverlayRequestAsyncLoadPrompt_Metropolis(void *,int,void *);
extern void modeOverlayRequestAsyncConfirmPrompt_Metropolis(void *,int,void *);
extern void vaModeRequestChange_Metropolis(int,int,int,int);
extern int vaModePopStackedChange_Metropolis(int,int);
extern void uiDrawModeChangePromptText_Metropolis(void);
extern int uiApplyModeChangePromptDecision_Metropolis(void);
extern void func_0x001950f8(int);

/* uiStartModeChangePrompt_Metropolis  3 instructions
 * proposed : uiStartModeChangePrompt  == uiStartModeChangePrompt_Metropolis 0x4a7210
 * contract : (int actionId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `actionId` is structurally a 0..8 dispatch selector, but the caller does not
 *            range-check the pending-mode argument before storing it
 *
 * ## STARTING A PROMPT IS ONLY A SELECTOR STORE PLUS A PHASE RESET
 *
 * `vaModeApplyPendingChange_Metropolis` calls this only while entering mode 0x12 and passes
 * its pending-change argument. `uiDispatchModeChangePrompt_Metropolis` later reads 0x243b20,
 * accepts selectors 0..8, and dispatches the matching prompt step routine. The second store
 * clears 0x243b24, whose neighbouring step routines treat 0, 1, and 2 as their phases.
 * Together those caller and consumer contracts justify both the proposed name and fields.
 *
 * The phase reset is deliberately the `jr $31` delay-slot store at 0x4a7218; it occurs after
 * the selector store even though the export cannot express delay-slot placement.
 */
void uiStartModeChangePrompt_Metropolis(int actionId)
{
    g_uiModeChangePromptAction_Metropolis = actionId;
    g_uiModeChangePromptPhase_Metropolis = 0;
}

/* uiClearModeChangePrompt_Metropolis  2 instructions
 * proposed : uiClearModeChangePrompt  == uiClearModeChangePrompt_Metropolis 0x4a7838
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selector zero is both the cleared value and a valid dispatch case; callers use
 *            this as completion/reset rather than an out-of-band inactive sentinel
 *
 * ## CLEARING RESELECTS CASE ZERO; IT DOES NOT CLEAR THE PHASE
 *
 * Every prompt step calls this after its phase reaches 2. The only instruction besides the
 * return is its delay-slot `sw $0,-17952($gp)`: 0x243b20 is cleared, while the adjacent phase
 * at 0x243b24 is deliberately preserved. The eight call sites and the dispatcher's read of
 * the same word justify the proposed clear-prompt name.
 */
void uiClearModeChangePrompt_Metropolis(void)
{
    g_uiModeChangePromptAction_Metropolis = 0;
}

/* uiRunModeChangeSaveCallback_Metropolis 7 instructions
 * proposed: uiRunModeChangeSaveCallback == TSV_symbol 0x4a7220
 * contract: forward directly to dirty-buffer write starter
 * confidence: high; risks: callee owns all global/error behavior
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRunModeChangeSaveCallback_Metropolis(void)
{ saveBufferStartDirtyWriteIfNeeded_Metropolis(); }

/* uiStepPopStackedModePrompt_Metropolis 39 instructions
 * proposed: uiStepPopStackedModePrompt == TSV_symbol 0x4a7240
 * contract: phase 0 invokes/clears optional callback then pops; phase 1 advances; phase 2 clears selector
 * confidence: high; risks: unexpected phases return the retail phase-derived value
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiStepPopStackedModePrompt_Metropolis(void)
{
    if (g_uiModeChangePromptPhase_Metropolis==0) {
        int result;
        if (g_uiModeChangeStackedCallback_Metropolis) {
            g_uiModeChangeStackedCallback_Metropolis();
            g_uiModeChangeStackedCallback_Metropolis=0;
        }
        result=vaModePopStackedChange_Metropolis(0,0);
        ++g_uiModeChangePromptPhase_Metropolis;
        return result;
    }
    if (g_uiModeChangePromptPhase_Metropolis==1) { g_uiModeChangePromptPhase_Metropolis=2; return 2; }
    if (g_uiModeChangePromptPhase_Metropolis==2) uiClearModeChangePrompt_Metropolis();
    return 2;
}

/* uiStepMarkDirtyModeChangePrompt_Metropolis 37 instructions
 * proposed: uiStepMarkDirtyModeChangePrompt == TSV_symbol 0x4a72e0
 * contract: phase 0 marks dirty, then phases 0/1 request mode 4 and increment; phase 2 clears
 * confidence: high; risks: unexpected phases no-op
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepMarkDirtyModeChangePrompt_Metropolis(void)
{
    int p=g_uiModeChangePromptPhase_Metropolis;
    if (p==2) { uiClearModeChangePrompt_Metropolis(); return; }
    if (p<0 || p>1) return;
    if (p==0) { modeOverlayFlagDirtyPrompt_Metropolis(); g_uiModeChangeDirty_Metropolis=1; }
    vaModeRequestChange_Metropolis(4,1,1,0); ++g_uiModeChangePromptPhase_Metropolis;
}

/* uiStepAsyncSaveModeChangePrompt_Metropolis 36 instructions
 * proposed: uiStepAsyncSaveModeChangePrompt == TSV_symbol 0x4a7378
 * contract: phase 0 opens async save; phases 0/1 request mode 4 and advance; phase 2 clears
 * confidence: high; risks: request results ignored
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepAsyncSaveModeChangePrompt_Metropolis(void)
{
    int p=g_uiModeChangePromptPhase_Metropolis;
    if (p==2) { uiClearModeChangePrompt_Metropolis(); return; }
    if (p<0 || p>1) return;
    if (p==0) modeOverlayRequestAsyncSavePrompt_Metropolis(uiRunModeChangeSaveCallback_Metropolis,0,0);
    vaModeRequestChange_Metropolis(4,1,1,0); ++g_uiModeChangePromptPhase_Metropolis;
}

/* uiStepAsyncLoadModeChangePrompt_Metropolis 36 instructions
 * proposed: uiStepAsyncLoadModeChangePrompt == TSV_symbol 0x4a7408
 * contract: phase 0 opens async load with save callback; phases 0/1 request mode 4 and advance
 * confidence: high; risks: callback naming reflects retail target despite load request
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepAsyncLoadModeChangePrompt_Metropolis(void)
{
    int p=g_uiModeChangePromptPhase_Metropolis;
    if (p==2) { uiClearModeChangePrompt_Metropolis(); return; }
    if (p<0 || p>1) return;
    if (p==0) modeOverlayRequestAsyncLoadPrompt_Metropolis(uiRunModeChangeSaveCallback_Metropolis,0,0);
    vaModeRequestChange_Metropolis(4,1,1,0); ++g_uiModeChangePromptPhase_Metropolis;
}

/* uiStepTimedAsyncSavePrompt_Metropolis 55 instructions
 * proposed: uiStepTimedAsyncSavePrompt == TSV_symbol 0x4a7498
 * contract: phase 0 opens/draws and seeds 30; phase 1 draws, decrements positive timer, applies at zero; phase 2 clears
 * confidence: high; risks: decision return ignored; modes 1/0x12 call 0x1950f8 before clear
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepTimedAsyncSavePrompt_Metropolis(void)
{
    int p=g_uiModeChangePromptPhase_Metropolis;
    if (p==0) {
        modeOverlayRequestAsyncSavePrompt_Metropolis(uiRunModeChangeSaveCallback_Metropolis,0,0);
        uiDrawModeChangePromptText_Metropolis(); g_uiModeChangeSaveTimer_Metropolis=30; ++g_uiModeChangePromptPhase_Metropolis;
    } else if (p==1) {
        uiDrawModeChangePromptText_Metropolis();
        if (g_uiModeChangeSaveTimer_Metropolis>0) --g_uiModeChangeSaveTimer_Metropolis;
        if (g_uiModeChangeSaveTimer_Metropolis==0) uiApplyModeChangePromptDecision_Metropolis();
    } else if (p==2) {
        if (g_currentModeId_Metropolis==1 || g_currentModeId_Metropolis==0x12) func_0x001950f8(1);
        uiClearModeChangePrompt_Metropolis();
    }
}

/* uiStepAsyncConfirmModeChangePrompt_Metropolis 37 instructions
 * proposed: uiStepAsyncConfirmModeChangePrompt == TSV_symbol 0x4a75b0
 * contract: phase 0 opens confirm; phases 0/1 request mode 4 and advance; phase 2 clears
 * confidence: high; risks: raw internal callback addresses are external semantic labels
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepAsyncConfirmModeChangePrompt_Metropolis(void)
{
    int p=g_uiModeChangePromptPhase_Metropolis;
    if (p==2) { uiClearModeChangePrompt_Metropolis(); return; }
    if (p<0 || p>1) return;
    if (p==0) modeOverlayRequestAsyncConfirmPrompt_Metropolis(g_uiConfirmAcceptCallback_Metropolis,0,g_uiConfirmFinishCallback_Metropolis);
    vaModeRequestChange_Metropolis(4,1,1,0); ++g_uiModeChangePromptPhase_Metropolis;
}

/* uiStepTimedAsyncConfirmPrompt_Metropolis 48 instructions
 * proposed: uiStepTimedAsyncConfirmPrompt == TSV_symbol 0x4a7648
 * contract: phase 0 opens/draws and seeds 30; phase 1 draws/counts/applies; phase 2 clears
 * confidence: high; risks: decision return ignored
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepTimedAsyncConfirmPrompt_Metropolis(void)
{
    int p=g_uiModeChangePromptPhase_Metropolis;
    if (p==0) {
        modeOverlayRequestAsyncConfirmPrompt_Metropolis(g_uiConfirmAcceptCallback_Metropolis,0,g_uiTimedConfirmFinishCallback_Metropolis);
        uiDrawModeChangePromptText_Metropolis(); g_uiModeChangeConfirmTimer_Metropolis=30; ++g_uiModeChangePromptPhase_Metropolis;
    } else if (p==1) {
        uiDrawModeChangePromptText_Metropolis();
        if (g_uiModeChangeConfirmTimer_Metropolis>0) --g_uiModeChangeConfirmTimer_Metropolis;
        if (g_uiModeChangeConfirmTimer_Metropolis==0) uiApplyModeChangePromptDecision_Metropolis();
    } else if (p==2) uiClearModeChangePrompt_Metropolis();
}

/* uiStepImmediateModeChangePrompt_Metropolis 26 instructions
 * proposed: uiStepImmediateModeChangePrompt == TSV_symbol 0x4a7708
 * contract: phase 0->1, 1->2, and phase 2 clears selector; all other phases no-op
 * confidence: high; risks: no external operation is performed
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiStepImmediateModeChangePrompt_Metropolis(void)
{ if (g_uiModeChangePromptPhase_Metropolis==0) g_uiModeChangePromptPhase_Metropolis=1; else if (g_uiModeChangePromptPhase_Metropolis==1) g_uiModeChangePromptPhase_Metropolis=2; else if (g_uiModeChangePromptPhase_Metropolis==2) uiClearModeChangePrompt_Metropolis(); }

/* uiDispatchModeChangePrompt_Metropolis 50 instructions
 * proposed: uiDispatchModeChangePrompt == TSV_symbol 0x4a7770
 * contract: selectors 1..8 route to phase handlers; selector 0 and all out-of-range values pop stacked mode
 * confidence: high; risks: retail leaves `$v0` as the selected callee's incidental return, so this semantic API is void
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiDispatchModeChangePrompt_Metropolis(void)
{
    switch (g_uiModeChangePromptAction_Metropolis) {
    case 1: uiStepAsyncLoadModeChangePrompt_Metropolis(); break;
    case 2: uiStepAsyncSaveModeChangePrompt_Metropolis(); break;
    case 3: uiStepAsyncConfirmModeChangePrompt_Metropolis(); break;
    case 4: uiStepMarkDirtyModeChangePrompt_Metropolis(); break;
    case 5: uiStepImmediateModeChangePrompt_Metropolis(); break;
    case 6: (void)uiStepPopStackedModePrompt_Metropolis(); break;
    case 7: uiStepTimedAsyncSavePrompt_Metropolis(); break;
    case 8: uiStepTimedAsyncConfirmPrompt_Metropolis(); break;
    default: (void)vaModePopStackedChange_Metropolis(0,0); break;
    }
}
