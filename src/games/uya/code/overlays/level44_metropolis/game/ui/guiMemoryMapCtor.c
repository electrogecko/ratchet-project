// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void *guiProgressBarBehaviorCtor_Metropolis(void *obj);
extern void *guiPlayerHudBundleCtor_Metropolis(unsigned char *obj);
extern void *guiTextBracketWidgetImagePairCtor_Metropolis(void *obj);

void *guiMemoryMapCtor_Metropolis(unsigned char *map)
{
    int i, j;
    unsigned char *p;

    /* Four rows of 26 progress bars, then a standalone bar. */
    {
        unsigned char *row;
        int group;
        row = map;
        for (group = 3; group != -1; row += 1560, group--) {
            p = row;
            for (j = 25; j != -1; j--, p += 60)
                guiProgressBarBehaviorCtor_Metropolis(p);
        }
    }
    guiProgressBarBehaviorCtor_Metropolis(map + 6240);

    p = map + 6304;
    for (i = 3; i != -1; i--, p += 2896)
        guiPlayerHudBundleCtor_Metropolis(p);

    p = map + 17888;
    for (i = 3; i != -1; i--, p += 560)
        guiTextBracketWidgetImagePairCtor_Metropolis(p);
    guiTextBracketWidgetImagePairCtor_Metropolis(map + 20128);
    return map;
}
