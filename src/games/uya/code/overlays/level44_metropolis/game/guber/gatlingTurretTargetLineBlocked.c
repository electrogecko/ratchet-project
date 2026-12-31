// shelf-compile-profile: g8_ps2eeas

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct Moby {
    unsigned char pad[0xAA];
    short oClass;
} Moby;

extern int vaCollLineFix_Metropolis(Vec4 *a, Vec4 *b, int mask, void *ignore, int flag);
extern Moby *g_globalStateMoby_Metropolis[4];

int gatlingTurretTargetLineBlocked_Metropolis(Vec4 *a, Vec4 *b, void *ignore)
{
    Vec4 x = *a, y = *b;
    int hit = vaCollLineFix_Metropolis(&x, &y, 0x12, ignore, 0);
    if (hit != 0) {
        Moby *m = g_globalStateMoby_Metropolis[0];
        if (m != 0) {
            short oc = m->oClass;
            if (oc == 0x107C || oc == 0x107E || oc == 0x10C2) {
                hit = 0;
            }
        }
    }
    return hit;
}
