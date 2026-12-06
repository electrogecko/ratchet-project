/* shelf-compile-profile: opt_stack */

struct Effect109aObj {
    unsigned char pad0[104];
    unsigned char *pvar;
    unsigned char pad1[42];
    unsigned short timer;
};

extern void vaFastDecTimeInt_Metropolis(void *);
extern void vaFastDecTimeShort_Metropolis(void *);

void effect109aTickTimers_Metropolis(struct Effect109aObj *obj)
{
    unsigned char *pv = obj->pvar;

    vaFastDecTimeInt_Metropolis(pv + 592);
    vaFastDecTimeShort_Metropolis(pv + 596);
    if (obj->timer < 0xffff)
    {
        obj->timer++;
    }
}
