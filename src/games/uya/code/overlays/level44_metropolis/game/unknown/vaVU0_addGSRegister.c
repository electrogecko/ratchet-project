/* shelf-compile-profile: g8_opt_stack_nosplit */

extern int D_001DD8C0;
extern unsigned char *D_249150[4];
void vaVU0_addGSRegister_Metropolis(unsigned int reg, unsigned long value) {
    unsigned char *p = *(unsigned char **)0x249150;
    *(int *)(p + 0) = 0x10000002;
    *(int *)(D_249150[0] + 4) = 0;
    *(int *)(D_249150[0] + 8) = 0;
    *(int *)(D_249150[0] + 0xC) = 0x50000002;
    *(int *)(D_249150[0] + 0x10) = 0x8001;
    *(int *)(D_249150[0] + 0x14) = 0x10000000;
    *(int *)(D_249150[0] + 0x18) = 0xE;
    *(int *)(D_249150[0] + 0x1C) = 0;
    *(unsigned long *)(D_249150[0] + 0x20) = value;
    *(unsigned int *)(D_249150[0] + 0x28) = reg;
    *(int *)(D_249150[0] + 0x2C) = 0;
    D_001DD8C0 = (int)(D_249150[0] + 0x30);
}
