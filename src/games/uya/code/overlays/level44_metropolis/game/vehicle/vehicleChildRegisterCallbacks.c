/* shelf-compile-profile: opt_stack */
typedef int s32;

struct Entry { s32 a, b, c, d, e, f, g; };
extern struct Entry D_3372C8[];

void vehicleChildRegisterCallbacks_Metropolis(s32 idx, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    D_3372C8[idx].a = a1;
    D_3372C8[idx].b = a2;
    D_3372C8[idx].c = a3;
    D_3372C8[idx].d = t0;
    D_3372C8[idx].e = t1;
    D_3372C8[idx].f = t2;
    D_3372C8[idx].g = t3;
}
