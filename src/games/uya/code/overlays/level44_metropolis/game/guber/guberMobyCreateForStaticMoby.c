/* shelf-compile-profile: g8_opt_stack_nosplit */
struct Moby {
    char pad0[0x34];
    unsigned short unk34;
};

struct GuberObj {
    char pad0[0x18];
    struct Moby *unk18;
    short unk1C;
    char pad1E[2];
    void *unk20;
    char pad24[8];
    char unk2C;
};

struct MobyFuncs {
    char pad0[8];
    void *unk8;
};

extern struct Moby *D_002485E0[];
extern int D_00249A70[];
extern struct GuberObj *guberObjectCreateLocal_Metropolis(int, int, int);
extern struct MobyFuncs *vaGetMobyFunctions_Metropolis(struct Moby *);
extern void guberMobyAttachToMoby_Metropolis(struct GuberObj *, struct Moby *);

struct GuberObj *guberMobyCreateForStaticMoby_Metropolis(struct Moby *moby, int uid, int a2) {
    struct GuberObj *obj;
    int u;
    if ((unsigned int)moby >= (unsigned int)D_002485E0[0]) {
        return 0;
    }
    u = D_00249A70[0];
    if (uid != -1) {
        u = uid;
    }
    obj = guberObjectCreateLocal_Metropolis(7, u, -1);
    if (obj != 0) {
        obj->unk18 = moby;
        obj->unk1C = moby->unk34;
        obj->unk20 = vaGetMobyFunctions_Metropolis(moby)->unk8;
        guberMobyAttachToMoby_Metropolis(obj, moby);
        obj->unk2C = a2;
    }
    return obj;
}
