// shelf-compile-profile: g8_opt_stack_nosplit_reversepair_eeas_loop6_g8

typedef struct { // 0xb4
    /* 0x00 */ char pad[127];
    /* 0x7f */ unsigned char count;
    /* 0x80 */ char gap[49];
    /* 0xb1 */ unsigned char flags;
    /* 0xb2 */ short index;
} Moby;

extern Moby *D_00248780[2];

void func_00474D00(Moby *moby)
{
    int i;
    unsigned p;

    if (moby->index < 0 || (moby->flags & 128))
        return;

    moby->count++;

    /* The reverse scan exits on a match without changing the counter again. */
    p = (unsigned)(D_00248780 + 1);
    for (i = 1; i >= 0; i--, p -= 4) {
        if (moby == *(Moby **)p)
            break;
    }
}
