int uiWidgetHasPackedFlag_Metropolis(char *p, int flag) { return (*(int*)(p + 12) & flag) != 0; }
