/* shelf-compile-profile: g8_opt_stack_fast */
extern void padUpdateFromRawPacket_Metropolis(void *, void *, int);

void padUpdateFromCachedPacket_Metropolis(void *padState)
{
    unsigned char *pad = (unsigned char *)padState;
    *(int *)(pad + 0x1A0) = 0;
    *(int *)(pad + 0x1AC) = *(int *)(pad + 0x348);
    *(int *)(pad + 0x1BC) = *(int *)(pad + 0x1B0);
    *(int *)(pad + 0x1B0) = 0;
    if (*(int *)(pad + 0x198) != 0 && pad[0x574] == 0) {
        int packetLength = (pad[0x575] & 0xF) * 2 + 2;
        if (packetLength > 20)
            packetLength = 20;
        padUpdateFromRawPacket_Metropolis(
            padState, pad + 0x574, packetLength);
    }
}
