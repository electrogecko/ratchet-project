/* shelf-compile-profile: shared */

typedef unsigned int u128 __attribute__((mode(TI)));

struct Effect109dGroundPVar {
    unsigned char pad[112];
    float f70;
    float f74;
};

struct Effect109dGroundObj {
    unsigned char pad[104];
    struct Effect109dGroundPVar *pvar;
};

extern int vaCollsphereFix_Metropolis(float *, int, struct Effect109dGroundObj *, float);

int effect109dProbeAdjustedGroundPoint_Metropolis(struct Effect109dGroundObj *obj, u128 *pos)
{
    float tmp[4];
    struct Effect109dGroundPVar *pv;

    *(u128 *)tmp = *pos;
    pv = obj->pvar;
    tmp[2] += pv->f74 + pv->f70;
    return vaCollsphereFix_Metropolis(tmp, 16, obj, pv->f70) == 0;
}
