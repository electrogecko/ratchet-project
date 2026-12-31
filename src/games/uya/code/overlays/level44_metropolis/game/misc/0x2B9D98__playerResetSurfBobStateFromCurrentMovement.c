// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));

struct Player
{
    char pad0[0x3D0];
    qword f3D0;
    char pad3E0[7];
    unsigned char mode;
    float f3E8;
    char pad3EC[0xC];
    short t0;
    short t1;
    char pad3FC[0xBB8];
    float thrust;
    char padFB8[8];
    qword fFC0;
    float fFD0;
    int fFD4;
    int fFD8;
};

extern void vaFastDecTimeShort_Metropolis(short *);
extern void playerUpdateTurnTowardIdealThrust_Metropolis(struct Player *);

void playerResetSurfBobStateFromCurrentMovement_Metropolis(struct Player *p)
{
    float scale;
    int mode;
    p->f3E8 = p->fFD0;
    p->f3D0 = p->fFC0;
    vaFastDecTimeShort_Metropolis(&p->t0);
    vaFastDecTimeShort_Metropolis(&p->t1);
    mode = p->mode;
    scale = 1.0f;
    if (mode == 0)
    {
        p->t1 = 3;
        if (p->t0 != 0)
        {
            scale = (float)(mode / 3);
        }
    }
    else if (mode == 1)
    {
        p->t0 = 3;
        if (p->t1 != 0)
        {
            scale = (float)((3 - p->t1) / 3);
        }
    }
    p->thrust *= scale;
    playerUpdateTurnTowardIdealThrust_Metropolis(p);
    p->fFD8 = 0;
    p->fFD4 = 0;
}
