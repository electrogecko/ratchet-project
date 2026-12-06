/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

struct OClass0cbe {
    u8 pad0[0x1C];
    int team;
    u8 pad20[0x40 - 0x20];
    int unk40;
    u8 pad44[0x68 - 0x44];
    int time;
    u8 pad6C[0xAC - 0x6C];
    void *unkAC;
    u8 padB0[0xB8 - 0xB0];
    int unkB8;
    int unkBC;
};

struct Moby {
    u8 pad0[0x68];
    struct OClass0cbe *pvar;
};

struct Event {
    u32 hdr;
    int timeBase;
};

struct D34F2E0 {
    u8 pad0[0x10];
    int unk10;
};

struct D34F4EC {
    u8 pad0[0x88];
    void *unk88[4];
};

extern struct D34F2E0 D_0034F2E0;
extern struct D34F4EC *g_34f4ec[];
extern void guberEventReadBytes_Metropolis(struct Event *, void *, int);
extern void teamControlActivatePathNode_Metropolis(void *, void *);

void oClass0cbeHandleGuberEvent_Metropolis(struct Moby *moby, struct Event *ev) {
    struct OClass0cbe *p = moby->pvar;
    switch (ev->hdr & 0xF) {
        case 0:
            p->unk40 = 1;
            break;
        case 1: {
            int val;
            guberEventReadBytes_Metropolis(ev, &val, 4);
            if (p->time == -1 || (int)(ev->timeBase + (ev->hdr >> 13)) < p->time) {
                D_0034F2E0.unk10 = val;
                p->time = ev->timeBase + (ev->hdr >> 13);
            }
            break;
        }
        case 2:
            teamControlActivatePathNode_Metropolis(p->unkAC, g_34f4ec[0]->unk88[p->team]);
            p->unkBC = 0;
            p->unkB8++;
            break;
    }
}
