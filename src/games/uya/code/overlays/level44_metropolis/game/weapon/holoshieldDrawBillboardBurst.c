// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    u8 pad[16];
    float angle;
} Burst;

typedef struct {
    u8 pad[16];
    float pos[4];
    u8 state, spare[71];
    Burst *burst;
} Moby;

extern float angleAddWrapPi_Metropolis(float, float);
extern void vaDrawBillboardQuad_Metropolis(float *, int, unsigned, int, float, float, float);
extern float randomAngleRadians_Metropolis(void);

void holoshieldDrawBillboardBurst_Metropolis(Moby *obj)
{
    Burst *burst;

    if (!obj || obj->state == 254 || obj->state == 253)
        return;
    burst = obj->burst;
    if (!burst)
        return;

    burst->angle = angleAddWrapPi_Metropolis(burst->angle, 0.0174532924f);
    vaDrawBillboardQuad_Metropolis(obj->pos, 57, 0x40505050, 1, 0.5f, 0.08f,
        angleAddWrapPi_Metropolis(burst->angle * 2.5f, 0.0f));
    vaDrawBillboardQuad_Metropolis(obj->pos, 42, 0x207f2040, 1, 0.5f, 0.08f,
        angleAddWrapPi_Metropolis(-burst->angle * 1.5f, 0.0f));
    vaDrawBillboardQuad_Metropolis(obj->pos, 44, 0x207f2040, 1, 0.5f, 0.08f,
        angleAddWrapPi_Metropolis(burst->angle, 0.0f));
    vaDrawBillboardQuad_Metropolis(obj->pos, 49, 0x20ff7f00, 1, 0.36f, 0.08f, burst->angle * 0.5f);
    vaDrawBillboardQuad_Metropolis(obj->pos, 49, 0x20ff7f, 1, 0.36f, 0.08f, burst->angle * -0.5f);
    vaDrawBillboardQuad_Metropolis(obj->pos, 47, 0x507f7f7f, 1, 0.11f, 0.08f,
        randomAngleRadians_Metropolis());
}
