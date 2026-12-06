/* shelf-compile-profile: sony991111_g0_o2_plain */
extern int g_family2LocalOwnerHost_Metropolis;

int family2MobySetLocalStateLatch_Metropolis(unsigned char *moby, int sequence)
{
    unsigned char *guber = *(unsigned char **)(moby + 0x90);

    if (guber == 0) {
        return 0;
    }
    *(unsigned char *)(guber + 0x30) = 1;
    *(int *)(guber + 0x3C) = g_family2LocalOwnerHost_Metropolis;
    *(int *)(guber + 0x40) = sequence;
    return 1;
}
