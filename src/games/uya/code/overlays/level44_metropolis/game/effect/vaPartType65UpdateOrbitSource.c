/* shelf-compile-profile: opt_stack */

struct Part65OrbitSrc {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    unsigned char f14;
};

struct Part65Orbit {
    unsigned char pad0[8];
    unsigned char f08;
    unsigned char pad1[3];
    float f0c;
    float f10;
    float pad2;
    float f18;
    float pad3;
    struct Part65OrbitSrc *src;
};

extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float angleAbsDelta_Metropolis(float, float);
extern void vaDeletePart_Metropolis(struct Part65Orbit *);
extern float fabsf(float);

void vaPartType65UpdateOrbitSource_Metropolis(struct Part65Orbit *p)
{
    struct Part65OrbitSrc *s = (struct Part65OrbitSrc *)&p->src;

    p->f08 += s->f14;
    s->f08 = angleAddWrapPi_Metropolis(s->f08, s->f0c);
    p->f0c += s->f10;
    p->f10 = p->src->f00 + s->f04 * vaFastCosf_Metropolis(s->f08);
    p->f18 = p->src->f08 + s->f04 * vaFastSinf_Metropolis(s->f08);
    if (angleAbsDelta_Metropolis(s->f08, p->src->f10) < fabsf(s->f0c + s->f0c))
    {
        vaDeletePart_Metropolis(p);
    }
}
