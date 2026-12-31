// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
struct Pvar
{
    Vec4 f0;
    Vec4 f10;
    Vec4 f20;
    int f30;
    int f34;
    int f38;
    float f3c;
    int f40;
    int f44;
    int f48;
    float f4c;
};
struct Moby
{
    Vec4 f0;
    Vec4 f10;
    unsigned char state;
    char pad21[0xB];
    float f2c;
    unsigned char f30;
    unsigned char f31;
    short f32;
    int f34;
    long f38;
    char pad40[0x28];
    struct Pvar *pvar;
    char pad6c[0x4C];
    struct Moby *owner;
};
extern struct Moby *vaMobyCreateFunc_Metropolis(int, int);

struct Moby *effectPathVisualCreateOClass1b79_Metropolis(struct Moby *owner, Vec4 *posA, Vec4 *posB, int arg3, int arg4, float f3c, float f2c, float f4c)
{
    Vec4 a = *posA;
    Vec4 b = *posB;
    struct Moby *m = vaMobyCreateFunc_Metropolis(0x1B79, 0x80);
    if (m != 0)
    {
        struct Pvar *pv;
        m->f30 = 0xFF;
        m->f32 = 0xFF;
        m->f31 = 1;
        m->state = 0;
        m->owner = owner;
        pv = m->pvar;
        m->f38 = owner->f38;
        m->f10 = pv->f0;
        pv->f0 = a;
        pv->f20 = b;
        pv->f4c = f4c;
        pv->f3c = f3c;
        pv->f44 = arg3;
        pv->f48 = arg4;
        pv->f38 = 0;
        pv->f34 = 0;
        m->f2c = f2c;
    }
    return m;
}
