// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    unsigned char reserved[0x88];
    int team[2];
} RadarObjectives;

extern RadarObjectives *g_34f4ec[];

int uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(void *player)
{
    int team = *(const int *)((unsigned char *)player + 0x2548);
    RadarObjectives *radar = g_34f4ec[0];
    register int slot __asm__("$3");

    if (radar->team[0] == team)
        slot = 0;
    else if (radar->team[1] == team)
        slot = 1;
    else {
        slot = 1;
        /* Keep the fallback conditional move separate from the second match. */
        __asm__ ("" : "+r"(slot));
        if (!team)
            slot = 0;
    }
    return slot;
}
