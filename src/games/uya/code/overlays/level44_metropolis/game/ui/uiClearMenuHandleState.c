void uiClearMenuHandleState_Metropolis(int *p) { p[0x0/4] = 0; }
int uiGetMenuHandleState_Metropolis(int *p) { return *(int*)(p + 0x0/4); }
void uiSetMenuHandleState_Metropolis(int *p, int v) { p[0x0/4] = v; }