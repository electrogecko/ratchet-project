/* shelf-compile-profile: shared */

void playerResetWhoHitMe_Metropolis(unsigned char *player)
{
    *(int *)(player + 9424) = -1;
    *(unsigned int *)(player + 9420) = 0xffffffff;
    *(int *)(player + 9308) = 0;
}
