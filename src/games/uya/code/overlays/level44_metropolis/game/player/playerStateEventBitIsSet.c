// shelf-compile-profile: g16_opt_stack_eventbits_ps2eeas
// shelf-hoist-only: D_001D72F4

typedef struct { // 0x1f0
    /* 0x000 */ unsigned char reserved[240];
    /* 0x0f0 */ unsigned int events[64];
} EventRecord;

extern EventRecord D_001FC830[];
extern int D_002404F0[4];

extern unsigned char D_001A5995[];
extern int D_001D72F4;

unsigned int playerStateEventBitIsSet_Metropolis(unsigned char *player, int event)
{
    register int id __asm__("$3");
    register int index __asm__("$5");
    int word;
    register unsigned mask __asm__("$4");

    if (!player[6676] || !*D_001A5995)
        return 1;
    if (D_001D72F4)
        return 1;

    id = player[9417];
    index = D_002404F0[id];
    word = event / 32;
    mask = 1U << (event & 31);
    /* Return the masked bit itself, including the high bit. */
    return D_001FC830[index].events[word] & mask;
}
