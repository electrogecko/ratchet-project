extern void func_194760(void);
extern void func_193680(void);
extern int func_194B28(int);
extern void func_194BE8(void);
extern int func_139048(void);
extern void assetRunImmediateTransferPump_Metropolis(char *, int, int);
extern void soundInitBackend_Metropolis(void);
extern void trackLoadGlobalHeader_Metropolis(void);
extern void trackLoadAuxBank_Metropolis(int);
extern void func_193C40(void);
extern int D_00240408, D_0024040C, D_002405A8, D_002405AC, D_00241264;
extern char *D_00240410, *D_00240414, *D_0025B9AC[];
extern int D_001F0B80[];
extern unsigned int D_001FE230[], D_001FE234[];

int levelLoadAdvanceStagedBootstrap_Metropolis(void)
{
    register unsigned int sentinel __asm__("$2");

    func_194760();
    func_193680();
    if (func_194B28(1)) {
        D_002405A8++;
        if (D_00241264 == 1 && D_002405A8 > 720) {
            D_002405AC = 1;
            D_00241264 = 0;
            if (D_00240408 < 3)
                D_00240408--;
            func_194BE8();
        }
        return 0;
    }

    if (func_139048() && !D_002405AC) {
        D_002405AC = 1;
        D_00241264 = 0;
        if (D_00240408 < 3)
            D_00240408--;
    }

    switch (D_00240408) {
    case 0: {
        register char *lower __asm__("$2");
        int offset;
        register int start __asm__("$8");
        register int count __asm__("$6");
        unsigned int first;
        register char *dest __asm__("$4");
        char *upper;
        unsigned int second;

        /* Reserve two buffers in whole 4 KiB pages, starting from the top. */
        first = ((D_001F0B80[7793] << 11) + 4095) & 0xfffff000;
        upper = D_0025B9AC[0] - first;
        D_00240414 = upper;
        second = (D_001F0B80[7789] << 11) + 4095;
        first = second & 0xfffff000;
        offset = D_001F0B80[7788];
        start = D_001F0B80[7785];
        count = D_001F0B80[7789];
        lower = upper - first;
        D_00240410 = lower;
        dest = lower;
        /* Publish both destinations before completing the sector sum. */
        __asm__ ("" : "+r"(start) : "r"(dest), "r"(lower));
        assetRunImmediateTransferPump_Metropolis(dest, offset + start, count);
        {
            register int next __asm__("$3") = D_00240408;
            D_00240408 = next + 1;
        }
        break;
    }

    case 1:
        assetRunImmediateTransferPump_Metropolis(
            D_00240414, D_001F0B80[7792] + D_001F0B80[7785], D_001F0B80[7793]);
        {
            register int next __asm__("$3") = D_00240408;
            D_00240408 = next + 1;
        }
        break;
    case 2:
        if (!D_0024040C) {
            soundInitBackend_Metropolis();
            trackLoadGlobalHeader_Metropolis();
            D_00240408++;
        }
        break;
    case 3:
        func_193680();
        sentinel = 0xffffffff;
        if (D_001FE230[0] != sentinel)
            D_00240408++;
        break;
    case 4:
        trackLoadAuxBank_Metropolis(0);
        D_00240408++;
        break;
    case 5:
        func_193680();
        sentinel = 0xffffffff;
        if (D_001FE234[0] != sentinel) {
            func_193C40();
            return 1;
        }
        break;
    }
    return 0;
}
