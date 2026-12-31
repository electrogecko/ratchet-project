// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void renderBuildTextureWindowPacket_Metropolis(int, int, int, int);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void renderEmitScreenStripClearPacket_Metropolis(int, int);

void func_00449820(int x, int y)
{
    int bits = x + y;
    if (bits > 16) bits = 16;
    renderBuildTextureWindowPacket_Metropolis(x, y, ((0x3ff000 - (4 << bits)) >> 13) << 13, 1);
    vaVU0_addGSRegister_Metropolis(0x47, 0x30000);
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044UL);
    renderEmitScreenStripClearPacket_Metropolis(256, 256);
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044UL);
}
