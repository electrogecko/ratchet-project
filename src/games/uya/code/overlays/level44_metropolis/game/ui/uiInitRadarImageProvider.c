/* shelf-compile-profile: shared */

extern char uiRadarImageProviderVtable_Metropolis[];

void *uiInitRadarImageProvider_Metropolis(void *self) {
    *(int *)((char *)self + 0) = 1;
    *(void **)((char *)self + 4) = uiRadarImageProviderVtable_Metropolis;
    *(int *)((char *)self + 8) = 0;
    *(int *)((char *)self + 0xC) = 0;
    *(int *)((char *)self + 0x10) = 0;
    return self;
}
