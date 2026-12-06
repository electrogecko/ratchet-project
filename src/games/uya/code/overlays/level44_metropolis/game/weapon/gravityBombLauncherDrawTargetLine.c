/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x24c9];
    u8 unk24c9;
} Sub40;

typedef struct {
    u8 pad0[0x10];
    int unk10;
    u8 pad14[0x20];
    int unk34;
    u8 pad38[8];
    Sub40* unk40;
} Pvars;

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0x47];
    Pvars* unk68;
} Moby;

extern int D_00241298;
extern void gfxDrawWorldSpaceLineEffect_Metropolis(Pvars*, int*, int, int, float);

void gravityBombLauncherDrawTargetLine_Metropolis(Moby* moby) {
    if (moby != 0 && moby->unk20 != 254 && moby->unk20 != 253) {
        Pvars* pv = moby->unk68;
        if (pv != 0 && pv->unk40 != 0 && pv->unk40->unk24c9 == D_00241298 && pv->unk34 != 0) {
            gfxDrawWorldSpaceLineEffect_Metropolis(pv, &pv->unk10, 0, 1, 1.0f);
        }
    }
}
