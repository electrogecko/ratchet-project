// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct { unsigned char bytes[16]; } Pattern;
typedef struct { Pattern entries[8]; } Group;

extern Group D_249A80[];

void playerSoundClearQueuedPatternGroup_Metropolis(const unsigned char *player)
{
    int i;
    int group = 0;
    int slot;

    if (player) {
        slot = player[0x557];
        if (slot == 255)
            return;
        group = player[0x54C] * 4 + slot;
    }

    {
        Group *groupData = &D_249A80[group];

        for (i = 7; i >= 0; --i)
            groupData->entries[i].bytes[0] = 0;
    }
}
