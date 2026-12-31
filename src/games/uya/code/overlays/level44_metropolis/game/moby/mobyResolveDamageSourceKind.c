typedef struct M {
    char pad[170];
    short id;
    char gap[12];
    struct M *parent;
} M;
extern char *D_002494A0[8];
extern short D_003BA090[][64];

int mobyResolveDamageSourceKind_Metropolis(M *m)
{
    int i, j;
    char *p;
    M *o;
    short w;
    switch (m->id) {
    case 4245: return 1;
    case 4238: case 4239: case 4240: return 5;
    case 4231: return 2;
    case 4247: return 3;
    case 4236: return 4;
    case 4249: return 6;
    case 4260: return 7;
    }
    for (i = 0; i < 8; i++) {
        p = D_002494A0[i];
        if (!p) continue;
        o = *(M **)(p + 0x450);
        if (m == o) return *(int *)(p + 0x478);
        if (m->parent && m->parent == o) return *(int *)(p + 0x478);
    }
    {
        short oc = m->id;
        for (j = 0; j < 16; j++) {
            w = D_003BA090[j][2];
            if (oc == w) return j;
            if (m->parent && m->parent->id == w) return j;
        }
    }
    return 255;
}
