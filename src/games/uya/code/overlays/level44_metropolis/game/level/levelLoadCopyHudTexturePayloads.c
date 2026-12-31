// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int *D_00240410;
extern unsigned D_002483A0[];
extern char D_00242EA0[], D_00242EB0[];
extern int D_0025B940[];
extern int *D_00248378;
extern int D_0024837C, D_00248380, D_00248384, D_00248388;
extern void *hudScratchAllocAligned_Metropolis(unsigned, int, char *, int);
extern void memCopyBlock16_Metropolis(void *, void *, unsigned);
extern void levelLoadReleaseHudTextureGroup_Metropolis(int, int);
extern int gfxQueueStagedQwordTransfer_Metropolis(void *, unsigned, unsigned, char *);
extern void hudTextureUploadGroupEntries_Metropolis(int, unsigned, int);
extern void func_1264E0(int);
extern void hudTextureApplyGroupBase_Metropolis(int, unsigned);
extern void func_0045D030(void);

void levelLoadCopyHudTexturePayloads_Metropolis(void)
{
    int *file = D_00240410;
    int *group;
    int base;
    unsigned size;
    int *globals;
    register int i __asm__("$6") = 0;
    unsigned *dest = D_002483A0;
    register unsigned mask __asm__("$5") = ~63U;
    int *length = file + 9;

    for (; i < 5; i++, length += 2)
        *dest++ = (*length + 63) & mask;

    size = (file[7] + 63) & ~63U;
    globals = D_0025B940;
    group = hudScratchAllocAligned_Metropolis(size, 0, D_00242EA0, 926);
    memCopyBlock16_Metropolis(group, (void *)(file[6] + (int)file), size);

    D_00248378 = group;
    D_0024837C = (int)group + group[1];
    D_00248380 = (int)group + group[2];
    D_00248388 = (int)group + group[3];
    D_00248384 = (int)group + group[4];

    base = globals[4] + 0x30000;
    if (group[21]) {
        unsigned units = ((file[9] + 63) & ~63U) >> 4;
        levelLoadReleaseHudTextureGroup_Metropolis(0, base);
        D_00248378[37] = gfxQueueStagedQwordTransfer_Metropolis(
            (void *)(file[8] + (int)file), units, units, D_00242EB0);
        hudTextureUploadGroupEntries_Metropolis(0, base, 1);
    }

    if (D_00248378[22]) {
        int data = (int)hudScratchAllocAligned_Metropolis(D_00248378[22], 0, D_00242EA0, 974);
        levelLoadReleaseHudTextureGroup_Metropolis(1, data);
        func_1264E0(0);
        hudTextureApplyGroupBase_Metropolis(1, data);
    }
    func_0045D030();
}
