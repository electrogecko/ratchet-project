// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void func_1264E0(int);
extern int func_00126620(int *, int);

int streamDmaKickCopy_Metropolis(int channel, int dst, int src, int length)
{
    int transfer[4];
    if (length <= 0) return 0;
    func_1264E0(0);
    transfer[0] = src;
    transfer[1] = dst;
    transfer[2] = length;
    transfer[3] = 0;
    while (!func_00126620(transfer, 1)) {}
    return length;
}
