// shelf-compile-profile: g8_opt_stack_ps2eeas

struct SoundKey {
    unsigned short id, frame;
};

extern int vaSoundMobyPlayFunc_Metropolis(int id, int flags, char *moby);

void mobyAnimPlaySequenceFrameSounds_Metropolis(unsigned char *moby, int sequence, unsigned short frame)
{
    unsigned char *model = *(unsigned char **)(moby + 36);
    unsigned char *anim;
    struct SoundKey *key;
    int i;
    int offset;

    /* Retail only checks the upper bound on the signed sequence index. */
    if (!model || sequence >= model[12])
        return;

    offset = sequence * 4;
    anim = *(unsigned char **)(model + offset + 72);
    if (!anim[18])
        return;

    key = (struct SoundKey *)(anim + (28 + anim[16] * 4));
    /* Stop at the first future key. Times use sixteenths of a frame. */
    for (i = 0; i < anim[18] && key[i].frame <= frame * 16; ++i)
        vaSoundMobyPlayFunc_Metropolis(key[i].id, 0, (char *)moby);
}
