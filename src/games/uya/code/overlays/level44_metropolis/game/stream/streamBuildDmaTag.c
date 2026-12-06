void streamBuildDmaTag_Metropolis(void *a0, unsigned int a1, unsigned int a2, unsigned int a3) {
    unsigned long long v = ((unsigned long long)a1 << 32) | ((unsigned long long)a2 << 28) | (unsigned long long)a3;
    *(unsigned long long*)a0 = v;
}
