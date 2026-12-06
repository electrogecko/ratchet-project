/* shelf-compile-profile: opt_stack */

typedef int u128 __attribute__((mode(TI)));
extern void *vaAllocPart_Metropolis(int type);
extern unsigned char func_0019D650(void);
extern unsigned char *D_0029302C;

void *vaPartType15Spawn_Metropolis(const void *pos, const void *vel, unsigned int colorA, unsigned int colorB, int count, int extra, float alpha) {
    unsigned char *p;
    if (count == 0) return 0;
    p = (unsigned char *)vaAllocPart_Metropolis(0x15);
    if (p != 0) {
        unsigned char *v;
        *(u128 *)(p + 0x10) = *(const u128 *)pos;
        *(unsigned int *)(p + 4) = colorA;
        p[1] = 0;
        *(float *)(p + 0xC) = alpha;
        p[9] = 0xA4;
        p[3] = 0x48;
        p[8] = func_0019D650();
        v = p + 0x20;
        p[2] = *D_0029302C;
        *(short *)(p + 0xA) = count;
        *(short *)(v + 0x18) = count;
        *(float *)(v + 0x1C) = alpha;
        *(unsigned int *)(v + 0x10) = colorA;
        *(unsigned int *)(v + 0x14) = colorB;
        *(short *)(v + 0x1A) = extra;
        *(u128 *)(p + 0x20) = *(const u128 *)vel;
    }
    return p;
}
