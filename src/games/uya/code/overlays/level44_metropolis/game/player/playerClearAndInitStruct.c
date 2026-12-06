/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_39E290[];
extern void memFill32_Metropolis(void *, s32, s32);
extern void playerInstallBaseVtable_Metropolis(void *);

void playerClearAndInitStruct_Metropolis(u8 *p) {
    memFill32_Metropolis(p, 0, 0x4500);
    playerInstallBaseVtable_Metropolis(p);
    *(void **)(p + 0x14) = D_39E290;
    *(u8 *)(p + 0x1A14) = 1;
    *(u8 *)(p + 0x44EF) = 5;
}
