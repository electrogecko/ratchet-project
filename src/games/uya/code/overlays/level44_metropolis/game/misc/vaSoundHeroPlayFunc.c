extern void vaSoundMobyPlayFunc_Metropolis(void *a0, void *a1, int a2);
void vaSoundHeroPlayFunc_Metropolis(void *a0, void *a1, void *a2) {
    vaSoundMobyPlayFunc_Metropolis(a1, a2, *(int*)((char*)a0+9508));
}
