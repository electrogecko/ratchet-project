// shelf-compile-profile: g8_opt_stack_ps2eeas

extern unsigned char D_1A5E50[];
extern int D_0034F2E0[];
extern int D_002407B0;
extern void matchStateInitSharedTables_Metropolis(int duration, void *data, void *a, void *b);
extern void vaUpdateNetworkedGameplaySystems_Metropolis(void);

void networkedGameplayWrapperUpdate_Metropolis(unsigned char *moby)
{
    unsigned char *settings = D_1A5E50;
    unsigned char *data;
    register int scale __asm__("$2");
    int units, duration;

    if (*(short *)(settings + 1592))
        *D_0034F2E0 = -1;
    if (!moby[32]) {
        if (!*(int *)(settings + 368)) {
            units = *(int *)(settings + 1540) & 7;
            scale = 300000;
        } else {
            scale = 60000;
            __asm__ ("" : : "r"(scale));
            units = D_002407B0;
        }

        units *= scale;
        /* Preserve the retail load and argument order around the zero fallback. */
        data = *(unsigned char **)(moby + 104);
        __asm__ ("" : : "r"(data));
        duration = units ? units : -1;
        __asm__ ("" : : "r"(duration));
        matchStateInitSharedTables_Metropolis(duration, data, data + 432, data + 512);
        moby[32] = 1;
        moby[48] = 255;
    } else {
        vaUpdateNetworkedGameplaySystems_Metropolis();
    }
}
