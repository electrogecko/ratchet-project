// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct Vec3
{
    float x, y, z;
};
struct Player
{
    char pad0[0x2524];
    void *path;
};

extern struct Player *D_2494A0;
extern struct Vec3 D_0028F860;
extern void mobyResolvePackedPathVector_Metropolis(void *, struct Vec3 *);
extern float vaFastArcTan_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);

void mobyUpdatePlayerPathDirectionGlobals_Metropolis(void)
{
    struct Vec3 v;
    float ang;
    if (D_2494A0 != 0 && D_2494A0->path != 0)
    {
        mobyResolvePackedPathVector_Metropolis(D_2494A0->path, &v);
    }
    else
    {
        float z = 0.0f;
        v.y = z;
        v.z = -0.99f;
        v.x = z;
    }
    ang = vaFastArcTan_Metropolis(v.x, v.y);
    D_0028F860.x = vaFastCosf_Metropolis(ang) * 0.14f;
    D_0028F860.y = vaFastSinf_Metropolis(ang) * 0.14f;
    D_0028F860.z = -0.99f;
}
