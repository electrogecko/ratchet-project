/* shelf-compile-profile: g8_ps2eeas */

#define ST (*(int *)0x240578)
#define FL (*(unsigned *)0x24057c)
extern int D_1A4568[];
#define CT D_1A4568[0]
extern unsigned D_001D4CEC;
void func_00465E50(void)
{
    unsigned int flags = FL;

    if (flags & 0x004) ST = 0x1E;
    if (flags & 0x002) ST = 0x1D;
    if (flags & 0x800) ST = 0x0C;
    if (flags & 0x080) {
        D_001D4CEC = (flags ^ 0x080) | 0x040;
        ST = 0x18;
        return;
    }
    if (flags & 0x100) {
        D_001D4CEC = (flags ^ 0x100) | 0x040;
        ST = 0x16;
        return;
    }
    if (CT != 2)
        ST = 4;
}