/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Guber {
    u32 f0;
    int f4;
    int f8;
    struct Guber* fc;
    u8 pad10[0x1c];
    u8 f2c;
} Guber;
extern int D_00249A70;
extern int D_00249A74;
extern Guber* D_002494C0[8];
extern struct Master *vaCreateMaster_Metropolis(void *, int);
void guberObjectCreateDeferredMasters_Metropolis(void) {
    int i;
    if (D_00249A70 != D_00249A74) {
        return;
    }
    for (i = 0; i < 8; i++) {
        Guber* g = D_002494C0[i];
        while (g != 0) {
            int flag = (g->f4 == -1);
            if (flag && ((g->f0 & 0x0f000000) >> 24) == 7 && g->f2c != 0) {
                flag = 0;
            }
            if (flag) {
                vaCreateMaster_Metropolis(g, 1);
            }
            g = g->fc;
        }
    }
}
