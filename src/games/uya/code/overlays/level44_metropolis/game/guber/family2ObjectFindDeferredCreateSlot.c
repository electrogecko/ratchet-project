// shelf-compile-profile: g8_opt_stack_vu0_nogcse_ps2eeas

struct DeferredCreate {
    int active, count;
    int ids[10];
};

extern struct DeferredCreate D_338150[40];
extern void *family2ObjectFindByUid_Metropolis(int uid);

int family2ObjectFindDeferredCreateSlot_Metropolis(void)
{
    int i, j;

    for (i = 0; i < 40; ++i) {
        if (!D_338150[i].active)
            return i;

        /* Retail exits on either lookup result, so only the first ID is tested. */
        for (j = 0; j < D_338150[i].count; ++j) {
            if (family2ObjectFindByUid_Metropolis(D_338150[i].ids[j]))
                break;
            D_338150[i].active = 0;
            return i;
        }
    }
    return -1;
}
