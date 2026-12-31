// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct Moby
{
    char pad0[0x34];
    unsigned short f34;
    char pad36[0x36];
    unsigned char soundId;
    unsigned char handle;
    char pad6E[0xA];
    union
    {
        unsigned long u64;
        struct
        {
            unsigned int lo;
            unsigned short hi0;
            unsigned short hi1;
        } p;
    } f78;
};

extern char D_001FE1A0[];
extern void soundStopHandle_Metropolis(int);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, struct Moby *);

void mobyAnimSyncLoopedSoundHandle_Metropolis(struct Moby *moby)
{
    if (moby->handle != 0xFF)
    {
        char *s = D_001FE1A0 + (moby->handle << 7);
        if (*(void **)(s + 0xDC) != moby)
        {
            moby->handle = 0xFF;
            return;
        }
        if (*(short *)(s + 0xCA) != moby->soundId || (moby->f34 & 0x40) != 0 || (moby->f78.p.hi0 & 0x8000) != 0)
        {
            soundStopHandle_Metropolis(moby->handle);
            moby->handle = 0xFF;
        }
    }
    else
    {
        if (moby->soundId != 0xFF && (moby->f34 & 0x40) == 0 && (moby->f78.u64 & 0x0004800000000000L) == 0)
        {
            moby->handle = vaSoundMobyPlayFunc_Metropolis(moby->soundId, 4, moby);
        }
    }
}
