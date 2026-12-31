// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

typedef struct { // 0x1b24
    /* 0x0000 */ int value[8];
    /* 0x0020 */ int prev[8];
    /* 0x0040 */ int pad[1720];
    /* 0x1b20 */ unsigned int changes;
} Sound;

typedef struct { // 0x14
    /* 0x00 */ int pad[3];
    /* 0x0c */ int music;
    /* 0x10 */ int volume;
} Settings;

extern Sound D_001FE1A0;
extern Settings D_001A5990;
extern void memCopyBlock16_Metropolis(void *, void *, int);

void soundCopyListenerStateBlock_Metropolis(void)
{
    int *prev = D_001FE1A0.prev;
    Sound *state = (Sound *)((char *)prev - 32);
    int i, level;
    int *current, *old;
    Sound *flags;

    memCopyBlock16_Metropolis(prev, state, 32);
    level = D_001A5990.volume;
    state->value[0] = level * 7 / 10;
    state->value[1] = D_001A5990.music;
    state->value[2] = level;
    state->value[3] = level * 6 / 10;
    state->value[4] = level * 6 / 10;
    state->value[5] = level * 25 / 32;

    current = state->value;
    flags = state;
    old = prev;
    for (i = 0; i < 6; i++) {
        int changed = *old != *current;

        flags->changes |= changed << i;
        old++;
        current++;
    }
}
