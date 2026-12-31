// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DA058
struct Stream
{
    int f0;
    int f4;
    int sector;
};

extern int D_001DA058;
extern char D_002458F0[16];
extern char D_00245908[16];
extern void func_1264E0(int);
extern int func_194B28(int);
extern int func_139048(void);
extern void func_11E718(char *);
extern int func_194A60(int, int, void *, unsigned char *);

int streamDiscReadPumpAsync_Metropolis(struct Stream *s, void *dst, int size)
{
    int ret = 0;
    if (D_001DA058 != 0)
    {
        func_1264E0(2);
        if (func_194B28(1) == 0)
        {
            D_001DA058 = 0;
            if (func_139048() == 0)
            {
                int sectors = size >> 11;
                ret = sectors << 11;
                s->sector += sectors;
            }
            else
            {
                func_11E718(D_002458F0);
            }
        }
    }
    else
    {
        unsigned char mode[4];
        mode[0] = 0x64;
        mode[1] = 0;
        mode[2] = 0;
        func_194B28(0);
        if (func_194A60(s->sector, size >> 11, dst, mode) != 0)
        {
            D_001DA058 = 1;
        }
        else
        {
            func_11E718(D_00245908);
        }
        ret = 0;
    }
    return ret;
}
