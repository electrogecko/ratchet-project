// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct { int value[8]; } Totals;

typedef struct { int value[4]; } Counts;

typedef struct { int value[2]; } Pair;

typedef struct {
    u8 reason, pad[3];
    int first, second;
    u8 type, mode;
    short a, b;
    u8 slots[8], pad1[2];
    int end;
    Totals totals;
    Counts counts;
    Pair scores, data, extra;
} Packet;

typedef struct {
    int first, second, type, mode, end;
    int pad;
    Totals totals;
    Pair scores, gap, data, extra;
    u8 pad1[320];
    Counts counts;
    u8 pad2[100];
    struct { int pad[34], slots[8]; } *players;
    int *results;
} Match;

extern Match D_0034F2E0;
/* The linker also names the totals field at match state + 24. */
extern struct {
    Totals totals;
    Pair scores, gap, data, extra;
    u8 pad1[320];
    Counts counts;
} D_0034F2F8;

extern u8 D_001A6624[], D_001A5F0C[];
extern void matchStateFinalizeEndState_Metropolis(int);

void matchStateReceiveForwardedSummaryPacket_Metropolis(Packet *p)
{
    int i;

    if (p->type == 129)
        return;

    if (p->type == 128) {
        D_001A6624[0] = 64;
        return;
    }

    if (p->type == 130) {
        D_0034F2F8.totals = p->totals;
        D_0034F2F8.counts = p->counts;
        D_0034F2F8.scores = p->scores;
        D_0034F2F8.data = p->data;
        D_0034F2F8.extra = p->extra;
        ((Match *)((char *)&D_0034F2F8 - 24))->results[3] = p->b;
        ((Match *)((char *)&D_0034F2F8 - 24))->results[2] = p->a;
        ((Match *)((char *)&D_0034F2F8 - 24))->end = p->end;
        matchStateFinalizeEndState_Metropolis(p->reason);
        return;
    }

    D_0034F2E0.type = p->type;
    D_0034F2E0.mode = p->mode;
    D_0034F2E0.first = p->first;
    D_0034F2E0.second = p->second;
    D_001A5F0C[0] = 0;

    for (i = 0; i < 8; ++i)
        D_0034F2E0.players->slots[i] = p->slots[i];
}
