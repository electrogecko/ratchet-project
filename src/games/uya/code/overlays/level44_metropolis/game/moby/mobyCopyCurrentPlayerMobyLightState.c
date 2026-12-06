/* shelf-compile-profile: opt_stack */

typedef unsigned int u64 __attribute__((mode(DI)));

struct LightPlayer {
    unsigned char pad[9508];
    unsigned char *moby;
};

extern struct LightPlayer *vaGetMissionDef_Metropolis(int);

void mobyCopyCurrentPlayerMobyLightState_Metropolis(unsigned char *moby)
{
    struct LightPlayer *player = vaGetMissionDef_Metropolis(0);

    if (player != 0 && player->moby != 0)
    {
        *(u64 *)(moby + 56) = *(u64 *)(player->moby + 56);
    }
}
