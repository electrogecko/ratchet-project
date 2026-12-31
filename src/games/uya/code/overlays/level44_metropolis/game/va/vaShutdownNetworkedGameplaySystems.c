// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void func_1999A8(void (*)(void));
extern void func_1999B0(void (*)(void));
extern void networkClearPacketHandlers_Metropolis(void);
extern int g_padStates_Metropolis[8][368];

void vaShutdownNetworkedGameplaySystems_Metropolis(void)
{
    int (*p)[368];
    func_1999A8(0);
    func_1999B0(0);
    networkClearPacketHandlers_Metropolis();
    p = g_padStates_Metropolis;
    do {
        (*p)[0x56c/4] = 0;
        (*p)[0x570/4] = 0;
        ++p;
    } while ((int)p < (int)(g_padStates_Metropolis + 8));
}
