// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern int g_family2LocalOwnerHost_Metropolis[];

int family2ObjectBuildPacketHeader_Metropolis(int word0, int word1, int word2, int word3, int *packet)
{
    int *data;
    if (!packet) return -1;
    packet[1] = g_family2LocalOwnerHost_Metropolis[0];
    data = packet + 2;
    data[0] = word0;
    data[1] = word1;
    data[3] = word3;
    data[2] = word2;
    return 24;
}
