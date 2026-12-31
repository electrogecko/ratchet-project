extern unsigned short D_2016D8[];
extern int D_00241598;

void uiMsgRememberRecentId_Metropolis(unsigned short id)
{
    int i;

    /* Retail reads the next slot before testing the count. */
    for (i = 0; D_2016D8[i] != id && i < D_00241598; ++i) {
    }
    if (i < D_00241598) {
        for (; i < D_00241598 - 1; ++i)
            D_2016D8[i] = D_2016D8[i + 1];
        D_2016D8[i] = 0;
        --D_00241598;
    }
    D_2016D8[D_00241598++] = id;
}
