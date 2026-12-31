/* shelf-compile-profile: g8_ps2eeas */

#define ST (*(int *)0x240578)
#define FL (*(unsigned *)0x24057c)
extern int D_1A4568[];
#define CT D_1A4568[0]
void func_004655F8(void)
{
    unsigned int flags;

    if (CT != 2) {
        ST = 4;
    } else {
        flags = FL;
        if ((flags & 4) != 0) {
            ST = 0x1E;
        } else if ((flags & 2) != 0) {
            ST = 0x1D;
        }
    }

    flags = FL;
    if ((flags & 0x80) != 0) {
        FL = (flags ^ 0x80) | 0x40;
        ST = 0x18;
    } else if ((flags & 0x100) != 0) {
        FL = (flags ^ 0x100) | 0x40;
        ST = 0x16;
    }
}