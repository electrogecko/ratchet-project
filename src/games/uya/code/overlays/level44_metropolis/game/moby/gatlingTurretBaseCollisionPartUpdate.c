/* shelf-compile-profile: shared */

struct GatlingBaseMoby {
    unsigned char pad0[32];
    unsigned char f20;
    unsigned char pad1[19];
    unsigned short flags;
    unsigned char pad2[50];
    int *pvar;
};

void gatlingTurretBaseCollisionPartUpdate_Metropolis(struct GatlingBaseMoby *moby)
{
    if (moby->f20 == 0)
    {
        if (moby->pvar[0] != 0)
        {
            moby->flags |= 0x8000;
        }
        moby->f20 = 1;
        moby->flags |= 1;
    }
}
