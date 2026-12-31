typedef struct Family2Obj Family2Obj;

typedef struct { // 0x100
    /* 0x00 */ char pad[32];
    /* 0x20 */ unsigned char state;
    /* 0x21 */ char gap[111];
    /* 0x90 */ Family2Obj *object;
    /* 0x94 */ char tail[108];
} Moby;

struct Family2Obj { // 0x44
    /* 0x00 */ int uid;
    /* 0x04 */ char pad[16];
    /* 0x14 */ void *ops;
    /* 0x18 */ int other;
    /* 0x1c */ Moby *moby;
    /* 0x20 */ int created;
    /* 0x24 */ int unused;
    /* 0x28 */ int first;
    /* 0x2c */ int second;
    /* 0x30 */ unsigned char owner;
    /* 0x31 */ unsigned char active;
    /* 0x32 */ char gap[6];
    /* 0x38 */ int count;
    /* 0x3c */ int param;
    /* 0x40 */ int tick;
};

typedef struct { // 0x10
    /* 0x00 */ int id;
    /* 0x04 */ int first;
    /* 0x08 */ int second;
    /* 0x0c */ int reserved;
} Entry;

extern Moby *D_002485DC;
extern Family2Obj D_00337360[];
extern char D_002463D0[4];
extern Entry D_003380B0[];
extern int D_001A5F78[];
extern int family2ObjectFindFreeSlot_Metropolis(void);
extern int family2ObjectFindClassCallbackIndex_Metropolis(int);
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void family2ObjectReleaseForMoby_Metropolis(Moby *);
extern void family2ObjectNoopMaintenance_Metropolis(void);

Moby *family2ObjectCreateOrReuseMoby_Metropolis(int type, int uid, int param,
        int owner, int index)
{
    register int slot __asm__("$17") = family2ObjectFindFreeSlot_Metropolis();
    int which;
    Moby *moby;
    Family2Obj *obj;

    __asm__ ("" : : "r"(slot));
    if (slot < 0)
        return 0;
    which = family2ObjectFindClassCallbackIndex_Metropolis(type);
    if (which < 0)
        return 0;

    if (index == -1) {
        moby = vaMobyCreateFunc_Metropolis(type, 1024);
        if (!moby)
            return 0;
    } else {
        family2ObjectReleaseForMoby_Metropolis(&D_002485DC[index]);
        /* Release can replace the pool. Read the base again. */
        {
            register Moby *pool __asm__("$3") = D_002485DC;

            moby = (Moby *)((index << 8) + (unsigned)pool);
        }
        moby->state = 0;
    }

    obj = (Family2Obj *)((slot * sizeof(*obj)) + (unsigned)D_00337360);
    obj->ops = D_002463D0;
    D_00337360[slot].owner = owner;
    D_00337360[slot].moby = moby;
    D_00337360[slot].active = 1;
    D_00337360[slot].created = *D_001A5F78;
    D_00337360[slot].uid = uid;
    D_00337360[slot].first = D_003380B0[which].first;
    D_00337360[slot].second = D_003380B0[which].second;
    D_00337360[slot].param = param;
    D_00337360[slot].tick = *D_001A5F78;
    D_00337360[slot].count = 0;
    moby->object = &D_00337360[slot];
    family2ObjectNoopMaintenance_Metropolis();
    return moby;
}
