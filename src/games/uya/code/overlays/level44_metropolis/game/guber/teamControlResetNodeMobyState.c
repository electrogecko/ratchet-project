// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct Moby Moby;
typedef struct {
    char pad[16];
    int value;
    char gap[48];
    unsigned short flags;
} Def;

typedef struct {
    unsigned mode;
    int zero, value;
    char gap[20];
    int counter, end;
} Timer;

typedef struct {
    char pad[48];
    float amount;
    short limit;
    char gap[458];
    Timer timer;
    char gap2[36];
    int index;
    char skip[8];
    Moby *child;
} Node;

struct Moby {
    char pad[36];
    Def *def;
    char gap[12];
    unsigned short flags;
    char gap2[50];
    Node *node;
    char gap3[44];
    int value;
    char gap4[12];
    unsigned char alpha;
    char rest[87];
};

extern int D_002412AC, D_001A5F78[];
extern Moby *D_002485DC;
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
extern int mobyIsOClass0cbe_Metropolis(Moby *);
extern int mobyIsOClass1a47_Metropolis(Moby *);

void teamControlResetNodeMobyState_Metropolis(Moby *moby)
{
    Node *node = moby->node;
    Timer *timer = &node->timer;

    moby->flags &= ~0x41;
    moby->flags |= moby->def->flags & 0x1000;
    moby->value = moby->def->value;
    node->child->flags |= 0x41;
    node->child->flags &= ~0x1000;
    node->child->value = 0;
    soundStopHandlesForOwner_Metropolis(node->child, 1);

    moby->alpha = 255;
    timer->zero = 0;
    timer->value = D_001A5F78[0];
    node->timer.mode = 0xffffffff;
    node->amount = node->limit;
    node->timer.end = D_002412AC + 60;
    node->timer.counter = 0;

    if (node->index >= 0 && !mobyIsOClass0cbe_Metropolis(&D_002485DC[node->index]))
        mobyIsOClass1a47_Metropolis(&D_002485DC[node->index]);
}
