/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x3B0];
    Vec3 unk3B0;
    char pad3BC[0x1078 - 0x3BC];
    int unk1078;
} Player;

typedef struct {
    char pad0[0x50];
    Player *unk50;
} PVar;

typedef struct {
    char pad0[0x68];
    PVar *unk68;
} Moby;

typedef struct {
    char pad0[3];
    unsigned char unk3;
    char pad4[4];
    unsigned int unk8;
    char padC[0xC];
    Vec3 unk18;
} Payload;

void mobyResolveOwningPlayerAndHandle_Metropolis(Moby *, Player **);
unsigned int vaGuberGetUID_Metropolis(int);

static inline void copy_vec3(Vec3 *dst, const Vec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void miniRocketTubePatchShotEventPayload_Metropolis(Moby *a0, Payload *a1) {
    if (a1->unk3 == 8) {
        PVar *pv = a0->unk68;
        Player *p = pv->unk50;
        if (p == 0) {
            mobyResolveOwningPlayerAndHandle_Metropolis(a0, &pv->unk50);
            p = a0->unk68->unk50;
            if (p == 0) {
                return;
            }
        }
        copy_vec3(&a1->unk18, &p->unk3B0);
        if (p->unk1078 != 0) {
            a1->unk8 = vaGuberGetUID_Metropolis(p->unk1078);
        } else {
            a1->unk8 = 0xFFFFFFFF;
        }
    }
}
