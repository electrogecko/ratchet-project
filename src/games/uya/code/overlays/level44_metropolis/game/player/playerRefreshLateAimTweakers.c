// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[656];
    float aim[6];
    char pad1[48];
    short state;
    char pad2[410];
    int mode, weapon;
    char pad3[36];
    int active;
    char pad4[1500];
    float first, firstYaw;
    char pad5[68];
    float firstScale;
    char pad6[96];
    float second, secondYaw;
    char pad7[68];
    float secondScale;
    char pad8[96];
    float pitch;
    char pad9[172];
    float tilt;
    char pad10[776];
    float scale;
    char pad11[2664];
    unsigned long mask;
} Player;

extern float vaFastArcTan_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);

static inline float absolute(float x)
{
    __asm__ ("abs.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

static inline int isAimed(int weapon)
{
    if (weapon == 6 || weapon == 12)
        return 1;
    return 0;
}

void playerRefreshLateAimTweakers_Metropolis(Player *p)
{
    float pitch, tilt;

    if (p->active) {
        p->firstScale = 0.01f;
        p->secondScale = 0.01f;
    }

    if (!(p->mask & 0xffff000000UL)) {
        int weapon = p->mode == 2 ? p->weapon : -1;
        int adjust = isAimed(weapon);
        if (adjust)
            p->scale = 0.1f;
    }

    if (absolute(p->aim[0]) > 0.015f || absolute(p->aim[1]) > 0.015f ||
        absolute(p->aim[2]) > 0.017453292f || absolute(p->aim[3]) > 0.017453292f ||
        absolute(p->aim[4]) > 0.017453292f || absolute(p->aim[5]) > 0.017453292f) {
        if (p->state == 1)
            return;
        p->firstYaw = -p->aim[2];
        p->secondYaw = -p->aim[3];
        pitch = vaFastArcTan_Metropolis(0.2f, p->aim[0]) * 1.2f;
        tilt = -vaFastArcTan_Metropolis(0.2f, p->aim[1]) * 1.2f;
        if (pitch > 0.78539816f)
            pitch = 0.78539816f;
        if (pitch < -0.17453292f)
            pitch = -0.17453292f;
        if (tilt > 0.17453292f)
            tilt = 0.17453292f;
        if (tilt < -0.78539816f)
            tilt = -0.78539816f;
        p->pitch = pitch;
        p->tilt = tilt;
        p->first = -angleSubWrapPi_Metropolis(p->aim[4], -pitch);
        p->second = -angleSubWrapPi_Metropolis(p->aim[5], -tilt);
    }
}
