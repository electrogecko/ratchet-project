/* shelf-compile-profile: shared */

extern char uiStreamingHudImageProviderVtable_Metropolis[];

void *uiInitStreamingHudImageProvider_Metropolis(void *self) {
    *(int *)((char *)self + 0) = 1;
    *(void **)((char *)self + 4) = uiStreamingHudImageProviderVtable_Metropolis;
    *(int *)((char *)self + 8) = 0;
    *(int *)((char *)self + 0xC) = 0;
    *(int *)((char *)self + 0x10) = 0;
    *(int *)((char *)self + 0x14) = 0;
    *(int *)((char *)self + 0x18) = 0;
    *(int *)((char *)self + 0x1C) = 0;
    return self;
}

int func_004A0330(void *self) {
    *(int *)self = 8;
    return 1;
}
