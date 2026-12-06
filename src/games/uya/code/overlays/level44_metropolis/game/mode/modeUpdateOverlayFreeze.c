/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef struct Obj64 {
    u8 pad0[0x64];
    void (*unk64)(struct Obj64 *);
} Obj64;
extern int g_modeCurrentGameplayMode_Metropolis[];
extern int D_001D4CEC;
extern Obj64 *D_00243EE8[];
void renderSetScreenClearRgb_Metropolis(int, int, int);
void vaModeRequestChange_Metropolis(int, int, int, int, int);
int modeNoPendingBlockingOverlay_Metropolis(void);
void frameClearTransientRenderState_Metropolis(void);
void soundUpdateListenerAndBackend_Metropolis(void);
void vaUpdateParts_Metropolis(void);
void mobyRefreshReusableDynamicSlotCount_Metropolis(void);
void frameUpdateGameplayCounters_Metropolis(void);
void uiMsgUpdatePopupState_Metropolis(void);

void modeUpdateOverlayFreeze_Metropolis(void) {
    Obj64 *o;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    if (g_modeCurrentGameplayMode_Metropolis[0] == 0 && (D_001D4CEC & 1) != 0) {
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        return;
    }
    if (modeNoPendingBlockingOverlay_Metropolis() != 0) {
        return;
    }
    frameClearTransientRenderState_Metropolis();
    soundUpdateListenerAndBackend_Metropolis();
    vaUpdateParts_Metropolis();
    mobyRefreshReusableDynamicSlotCount_Metropolis();
    o = D_00243EE8[0];
    o->unk64(o);
    frameUpdateGameplayCounters_Metropolis();
    uiMsgUpdatePopupState_Metropolis();
}
