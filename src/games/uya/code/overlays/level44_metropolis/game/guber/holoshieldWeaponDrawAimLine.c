// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    unsigned int color[2];
} Style;
typedef struct {
    char pad[6676];
    u8 local;
    char gap[2675];
    short value;
    char tail[154];
    u8 *moby;
} Player;
typedef struct {
    Vector start, end;
    char pad[36];
    int active, aligned, unused;
    Player *player;
    float angle;
} State;
typedef struct {
    char pad[32];
    u8 state;
    char gap[71];
    State *data;
    char pad2[62];
    short oClass;
} Moby;
extern Style D_00247020[];
extern void guiResolvePlayerRelativeVector_Metropolis(Player *, float *, float *);
extern float vecDot3_Metropolis(float *, float *);
extern void gfxDrawWorldSpaceLineEffect_Metropolis(float *, float *, Style *, int, float);
extern int playerGetGuardedWeaponAmmo_Metropolis(Player *, int);
extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
extern float angleAddWrapPi_Metropolis(float, float);
extern void vaDrawBillboardQuad_Metropolis(float *, int, unsigned, int, float, float, float);
extern float randomAngleRadians_Metropolis(void);

void holoshieldWeaponDrawAimLine_Metropolis(Moby *moby)
{
    Vector dir;
    Style style;
    Vector pos;
    State *p;
    Player *player;

    if (!moby || moby->oClass != 4261 || moby->state == 254 || moby->state == 253)
        return;
    p = moby->data;
    if (!p)
        return;

    player = p->player;
    guiResolvePlayerRelativeVector_Metropolis(player, p->start, dir);
    if (vecDot3_Metropolis(p->end, dir) <= 0.9f)
        p->aligned = 0;
    else
        p->aligned = 1;

    style = D_00247020[0];
    if (p->active && player->local) {
        if (p->aligned)
            gfxDrawWorldSpaceLineEffect_Metropolis(p->start, p->end, 0, 1, 1.f);
        else
            gfxDrawWorldSpaceLineEffect_Metropolis(p->start, p->end, &style, 1, 1.f);
    }

    if (!playerGetGuardedWeaponAmmo_Metropolis(player, -1) || !player->moby ||
        !((player->moby[52] ^ 1) & 1) || player->value)
        return;

    mobyGetJointWorldPosition_Metropolis(moby, 1, pos);
    p->angle = angleAddWrapPi_Metropolis(p->angle, 0.017453292f);
    vaDrawBillboardQuad_Metropolis(pos, 57, 0x50505050, 1, 0.25f, 0.f,
        angleAddWrapPi_Metropolis(p->angle * 2.5f, 0.f));
    vaDrawBillboardQuad_Metropolis(pos, 42, 0x307f2040, 1, 0.25f, 0.f,
        angleAddWrapPi_Metropolis(-p->angle * 1.5f, 0.f));
    vaDrawBillboardQuad_Metropolis(pos, 44, 0x307f2040, 1, 0.25f, 0.f,
        angleAddWrapPi_Metropolis(p->angle, 0.f));
    vaDrawBillboardQuad_Metropolis(pos, 49, 0x30ff7f00, 1, 0.18f, 0.f, p->angle * 0.5f);
    vaDrawBillboardQuad_Metropolis(pos, 49, 0x30ff7f, 1, 0.18f, 0.f, p->angle * -0.5f);
    vaDrawBillboardQuad_Metropolis(pos, 47, 0x607f7f7f, 1, 0.06f, 0.f,
        randomAngleRadians_Metropolis());
}
