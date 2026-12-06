/* shelf-compile-profile: shared */

struct MobyManipulator_Metropolis {
    unsigned char f00;
    unsigned char f01;
    short pad0;
    void *f04;
    void *f08;
    char pad1[28 - 12];
    float f1c;
    float f20;
    float f24;
    float f28;
};

void mobyAttachManipulator_Metropolis(
    char *moby, int a1, struct MobyManipulator_Metropolis *s) {
    int *tbl;
    if (s->f01 != 0) {
        return;
    }
    s->f01 = 1;
    s->f00 = a1;
    s->f1c = 1.0f;
    s->f20 = 1.0f;
    s->f24 = 1.0f;
    s->f28 = 1.0f;
    tbl = *(int **)(*(char **)(moby + 36) + 28);
    if (a1 < tbl[0]) {
        unsigned char *p = (unsigned char *)tbl[1 + (a1 & 0xff)];
        s->f04 = (void *)(0x70000000u + (p[p[0] + 4] << 6));
        s->f08 = *(void **)(moby + 84);
        *(void **)(moby + 84) = s;
    }
}
