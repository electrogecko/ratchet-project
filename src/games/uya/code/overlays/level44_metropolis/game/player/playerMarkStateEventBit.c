// shelf-compile-profile: g16_opt_stack_eventbits_ps2eeas

typedef struct { // 0x1f0
    /* 0x000 */ unsigned char reserved[240];
    /* 0x0f0 */ unsigned int events[64];
} EventRecord;

extern EventRecord D_001FC830[];
extern int D_002404F0[4];

void playerMarkStateEventBit_Metropolis(unsigned char *player, int event)
{
    if (player[6676]) {
        int id = player[9417];
        int *ids = D_002404F0;
        int index = ids[id];
        int word = event / 32;
        register unsigned mask __asm__("$5") = 1U << (event & 31);

        D_001FC830[index].events[word] |= mask;
    }
}
