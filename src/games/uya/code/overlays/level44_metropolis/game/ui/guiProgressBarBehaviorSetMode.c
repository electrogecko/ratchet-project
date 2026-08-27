void guiProgressBarBehaviorSetMode_Metropolis(char *p, int val) {
    *(int*)(p + 44) = val;
}
void guiProgressBarBehaviorSetFillHeight_Metropolis(char *p, int height) {
    *(float*)(*(char**)(p + 4) + 4) = (float)height;
}
void guiProgressBarBehaviorSetColor_Metropolis(char *p, int val) {
    *(int*)(p + 56) = val;
}