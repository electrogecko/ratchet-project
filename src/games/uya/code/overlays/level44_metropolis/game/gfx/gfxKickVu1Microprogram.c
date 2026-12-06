/* shelf-compile-profile: g8_opt_stack */
void fastBusyWait_Metropolis(int);

void gfxKickVu1Microprogram_Metropolis(unsigned int a0) {
    while ((*(volatile unsigned int *)0x10008000 & 0x100) != 0) {
        fastBusyWait_Metropolis(0x10);
    }
    *(volatile unsigned int *)0x10008020 = 0;
    *(volatile unsigned int *)0x10008030 = a0 & 0xFFFFFFF;
    *(volatile unsigned int *)0x10008000 = 0x145;
    while ((*(volatile unsigned int *)0x10008000 & 0x100) != 0) {
        fastBusyWait_Metropolis(0x10);
    }
}
