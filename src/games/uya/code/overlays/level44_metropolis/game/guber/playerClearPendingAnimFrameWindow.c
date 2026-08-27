void playerClearPendingAnimFrameWindow_Metropolis(char *p) { *(int*)(p + 1592) = 0; *(int*)(p + 1584) = -1; }

void playerSetPendingAnimFrameSnapDelay_Metropolis(char *p, int a1) {
    int v = (a1 == -1) ? 5 : a1;
    *(int*)(p + 1592) = v;
}
