// shelf-compile-profile: g8_o1_opt_stack_eeas_loop6_g0

typedef struct {
    unsigned char pad[0x24];
    void *record;
    unsigned char tail[0xd8];
} DynamicMoby;

extern DynamicMoby *D_002485DC;
extern DynamicMoby *D_002485E4;

void *mobyGetLastDynamicClassRecord_Metropolis(void)
{
    DynamicMoby *it = D_002485DC;
    DynamicMoby *end = D_002485E4;
    /* The empty list returns its end pointer. */
    void *last = end;

    while (it != end) {
        last = it->record;
        ++it;
    }
    return last;
}
