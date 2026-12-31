// shelf-compile-profile: g8_opt_stack_notifyevent_ps2eeas_g8
// shelf-hoist-only: D_001D5A1C D_001DA9C0

typedef struct { // 0x48
    /* 0x00 */ int active;
    /* 0x04 */ char pad[32];
    /* 0x24 */ int id;
    /* 0x28 */ int value;
    /* 0x2c */ char reserved[20];
    /* 0x40 */ int start;
    /* 0x44 */ int counter;
} Notification;

extern unsigned char D_001A5995[];
extern int D_001D5A1C, D_001DA9C0;
extern Notification D_003B61E0;
extern int D_002257E0[];
extern int D_0039DA18[];
extern void playerMarkStateEventBit_Metropolis(unsigned char *, int);

void playerQueueStateEventNotification_Metropolis(unsigned char *player, int event)
{
    register int id __asm__("$6");
    register int value __asm__("$7");
    int start;

    if (!*D_001A5995 || !player[6676] || D_001D5A1C < 10)
        return;
    if (D_003B61E0.active || D_003B61E0.id != -1)
        return;
    if (D_002257E0[27] || D_002257E0[9] != -1 || D_002257E0[37])
        return;

    id = D_0039DA18[event * 2];
    value = D_0039DA18[event * 2 + 1];
    start = D_001DA9C0;

    D_003B61E0.value = value;
    D_003B61E0.id = id;
    D_003B61E0.start = start;
    D_003B61E0.counter = 0;
    playerMarkStateEventBit_Metropolis(player, event);
}
