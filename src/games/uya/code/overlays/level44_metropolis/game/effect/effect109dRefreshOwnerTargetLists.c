// shelf-compile-profile: g32_opt_stack_eeas_loop6_g32

extern unsigned char *D_002495C0[8];

void effect109dRefreshOwnerTargetLists_Metropolis(void)
{
    int i;

    for (i = 0; i < 8; ++i) {
        unsigned char *owner = D_002495C0[i];
        if (owner) {
            int *list = *(int **)(owner + 104);
            if (list) {
                int j;

                /* Retail counts down without touching any entries. */
                for (j = 0; j < *list; ++j) {
                }
            }
        }
    }
}
