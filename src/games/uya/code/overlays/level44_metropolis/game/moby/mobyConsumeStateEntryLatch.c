/* shelf-compile-profile: sony991111_g8_o2 */
int mobyConsumeStateEntryLatch_Metropolis(unsigned char *moby)
{
    unsigned char v = moby[0xBE];

    if (!((v ^ 1) & 1)) {
        return 0;
    }
    moby[0xBE] = (unsigned char)(v | 1);
    return 1;
}
