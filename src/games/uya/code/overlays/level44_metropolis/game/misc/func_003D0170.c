// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
struct Part3eSub
{
    int f0;
    int f4;
    float f8;
    int fc;
};
struct Part3e
{
    int f0;
    unsigned int color;
    unsigned char f8;
    char pad9[0x3];
    float fc;
    qword pos;
    struct Part3eSub sub;
};
struct Pvar3d0170
{
    char pad0[0x30];
    struct Part3e *slots[4];
    char pad40[0x3];
    unsigned char flag43;
};
extern struct Part3e *vaPartType3eSpawnFollowOffsetFade_Metropolis(qword *, int, int, int);

void func_003D0170(char *moby, qword *pos, int idx)
{
    struct Pvar3d0170 *pvar = *(struct Pvar3d0170 **)(moby + 0x68);
    if (pvar->slots[idx] == 0)
    {
        pvar->slots[idx] = vaPartType3eSpawnFollowOffsetFade_Metropolis(pos, 0, 1, 0);
        if (pvar->slots[idx] != 0)
        {
            struct Part3eSub *sub = &pvar->slots[idx]->sub;
            sub->fc = 0;
            sub->f8 = 0.25f;
            pvar->slots[idx]->fc = 60000.0f;
            if (pvar->flag43 != 0)
            {
                pvar->slots[idx]->color = 0x7F003F7F;
            }
            else
            {
                pvar->slots[idx]->color = 0x7F7F4040;
            }
        }
    }
    else
    {
        pvar->slots[idx]->pos = *pos;
        pvar->slots[idx]->f8 += 4;
    }
}
