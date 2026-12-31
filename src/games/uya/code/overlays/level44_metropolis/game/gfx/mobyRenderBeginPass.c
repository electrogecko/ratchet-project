// shelf-compile-profile: g8_opt_stack_ps2eeas

extern unsigned short D_00110780[];
extern unsigned char D_00110790[], D_00100080[], D_28F920[];
extern unsigned int D_002481D8, D_002481F8, D_002481F0, D_00249154, D_002485D8;
extern int D_00240470, D_00240474, D_00248624;
extern unsigned int *D_00249150, *D_002485D0;
extern unsigned char *D_00248628;

extern void gfxEmitFrameDmaRefTag_Metropolis(unsigned int address, unsigned int tag);
extern void gfxKickVu1Microprogram_Metropolis(unsigned int address);
extern void vaVU0_addGSRegister_Metropolis(unsigned int reg, unsigned long value);

void mobyRenderBeginPass_Metropolis(void)
{
    gfxEmitFrameDmaRefTag_Metropolis((unsigned int)D_00110790, D_00110780[0]);
    D_002481D8 = 6;
    gfxKickVu1Microprogram_Metropolis((unsigned int)D_00100080);
    vaVU0_addGSRegister_Metropolis(71, 0x5360b);

    {
        unsigned *cursor = D_00249150;
        unsigned limit = D_002481F8 - 0x10000;
        unsigned char *pool = D_28F920;
        int frame = D_00240474;

        /* Reserve one quadword for the tag written by mobyRenderEmitWorldStateChain. */
        D_002485D0 = cursor;
        cursor += 4;
        D_00240470 = frame;
        D_00249150 = cursor;
        D_00248628 = pool;
        D_00249154 = limit;
        D_002485D8 = D_002481F0;
        D_00248624 = 0;
    }
}
