// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecTransformByMatrix4_Metropolis(float *, float *, char *);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);

void playerConvertThrustToMotion_Metropolis(char *player, float yaw)
{
    union { qword q; float f[4]; } out;
    union { qword q; float f[4]; } tmp;
    float angle = *(float *)(player + 0xB8);
    float speed;
    if (yaw <= 3.1415927f)
    {
        angle = yaw;
    }
    speed = *(float *)(player + 0xFB4);
    if (*(unsigned char *)(player + 0x1A06) != 0)
    {
        tmp.f[0] = vaFastCosf_Metropolis(0.0f) * speed;
        tmp.f[1] = vaFastSinf_Metropolis(0.0f) * speed;
        tmp.f[2] = 0.0f;
        vecTransformByMatrix4_Metropolis(tmp.f, tmp.f, player + 0x20);
        out.q = tmp.q;
    }
    else
    {
        vecFromSphericalAngles_Metropolis(out.f, speed, angle, *(float *)(player + 0x2B4));
    }
    *(qword *)(player + 0x120) = out.q;
}
