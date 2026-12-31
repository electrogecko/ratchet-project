// shelf-compile-profile: g64_opt_stack_eeas_loop6_g64

extern unsigned char D_241530[60];
extern int D_1A5180[60];

void levelMarkVisitedAndRemember_Metropolis(int level)
{
    register int i __asm__("$3");
    int count;

    if (D_241530[level])
        return;

    /* Retail runs this count-only loop before setting the flag. */
    for (i = 0; i < 60; ++i) {
    }
    D_241530[level] = 1;

    if (level < 30 && level != 24) {
        int j;

        count = 0;
        for (j = 0; j < 60; ++j) {
            if (D_1A5180[j])
                ++count;
        }
        /* Retail assumes the history still has space. */
        D_1A5180[count] = level;
    }
}
