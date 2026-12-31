// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern int vaModePopStackedChange_Metropolis(int, int);
extern void renderSetScreenClearRgb_Metropolis(int, int, int);
extern int D_259980[];
typedef struct { // 0x100
    /* 0x00 */ char reserved[0x34];
    /* 0x34 */ unsigned short flags;
    /* 0x36 */ char rest[0xCA];
} Moby;
extern Moby *D_002485DC, *D_002485E4;

void vaExitMode7OverlayFreeze_Metropolis(void)
{
    Moby *p;
    vaModePopStackedChange_Metropolis(0, 0);
    renderSetScreenClearRgb_Metropolis(D_259980[151], D_259980[152], D_259980[153]);
    for (p = D_002485DC; p < D_002485E4; ++p)
        p->flags &= 0xff7f;
}
