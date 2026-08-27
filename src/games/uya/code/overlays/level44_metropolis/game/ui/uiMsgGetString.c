extern int uiMsgResolveLocalizedId_Metropolis(void);
extern int vaUiMsgStringFunc_Metropolis(int a0);
int uiMsgGetString_Metropolis(void) {
    int v = uiMsgResolveLocalizedId_Metropolis();
    return vaUiMsgStringFunc_Metropolis(v);
}
