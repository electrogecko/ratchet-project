void guiProgressBarBehaviorSetMaxValue_Metropolis(char *p, int val) {
    *(int*)(p + 52) = val;
}