// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern unsigned D_001A4CD0[];
extern int D_00244000;
extern int levelGetLoadedSceneId_Metropolis(void);
extern int levelGetPreviousSceneId_Metropolis(void);

int levelTrySelectTransitionCase_Metropolis(int current, int previous, int index)
{
    register int anyScene __asm__("$19") = -1;

    if (current != anyScene && levelGetLoadedSceneId_Metropolis() != current)
        return 0;
    if (previous != anyScene && levelGetPreviousSceneId_Metropolis() != previous)
        return 0;

    {
        /* Use the same four-index stride as the stream request. */
        unsigned word = (unsigned)index >> 2;
        unsigned *visited = D_001A4CD0;
        unsigned mask = 1u << (index & 31);

        if (visited[word] & mask)
            return 0;
    }
    D_00244000 = index;
    return 1;
}
