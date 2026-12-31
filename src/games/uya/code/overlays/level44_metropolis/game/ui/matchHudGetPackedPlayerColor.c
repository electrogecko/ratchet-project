extern unsigned char D_246449[24], D_24644A[24], D_1DABB8[24];

unsigned matchHudGetPackedPlayerColor_Metropolis(int i)
{
    int j = i * 3;
    return (D_24644A[j] << 16) | 0x80000000U | (D_246449[j] << 8) | D_1DABB8[j];
}
