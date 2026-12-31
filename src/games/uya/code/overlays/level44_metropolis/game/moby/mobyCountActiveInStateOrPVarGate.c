// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
extern unsigned short *D_28EAA0[];
extern u8 *D_002485DC;
extern float *mobyGetPVarStateObject_Metropolis(u8 *);

int mobyCountActiveInStateOrPVarGate_Metropolis(int group, int excluded, int gate)
{
    unsigned short *list, *first;
    int count;

    if (group == -1 || group == 255)
        return 0;
    count = 0;
    first = D_28EAA0[group];
    if (!first)
        return 0;

    /* Each entry holds a 15-bit index. The high bit marks the last object. */
    list = first;
    do {
        int index = *list & 0x7fff;
        u8 *obj = (u8 *)((index << 8) + (unsigned int)D_002485DC);

        if ((signed char)obj[32] < 0)
            continue;
        if (excluded != -1 && obj[32] == excluded)
            continue;
        if (gate) {
            float *value = mobyGetPVarStateObject_Metropolis(obj);
            if (!value || *value > 0)
                count++;
        } else {
            count++;
        }
    } while ((short)*list++ >= 0);
    return count;
}
