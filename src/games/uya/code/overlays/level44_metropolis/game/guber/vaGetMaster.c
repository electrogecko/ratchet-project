// shelf-compile-profile: g8_opt_stack_nosplit_eeas_loop6_g8

typedef struct Master {
    unsigned uid;
    struct Master *next;
    struct Master *prev;
} Master;

extern int D_00246150[];
extern unsigned char *D_00249560[];
extern Master *D_00249520[];

Master *vaGetMaster_Metropolis(unsigned uid)
{
    register unsigned tag __asm__("$4") = uid >> 22;
    unsigned offset = tag & 60;
    register int *sizes __asm__("$3") = D_00246150;
    register unsigned char **bases __asm__("$2") = D_00249560;
    register Master *p __asm__("$3");
    unsigned index = uid & 0xfff;
    unsigned stride;
    register unsigned char *base __asm__("$6");

    /* Keep the slot index live across both class table address loads. */
    __asm__ ("" : "+r"(sizes), "+r"(index));
    __asm__ ("" : "+r"(bases), "+r"(index), "+r"(offset));
    sizes = (int *)(offset + (unsigned)sizes);
    bases = (unsigned char **)(offset + (unsigned)bases);
    stride = *sizes;
    base = *bases;
    index *= stride;
    p = (Master *)(base + index);
    if (p->uid == uid)
        return p;

    /* A stale slot can still resolve through the active list. */
    {
        Master **heads = D_00249520;

        __asm__ ("" : "+r"(heads));
        p = *(Master **)(offset + (unsigned)heads);
    }
    while (p) {
        if (p->uid == uid)
            return p;
        p = p->next;
    }
    return 0;
}
