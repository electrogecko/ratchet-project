extern unsigned char D_241480[];
extern unsigned char D_00241477;
extern unsigned char D_0024148F;
extern int D_00249070;
extern unsigned char *D_00249064;
extern void memClear_Metropolis(void *block, int size);

void renderToggleRecordFlag8_Metropolis(int reset)
{
    int i;
    unsigned char *record;

    if (reset)
        memClear_Metropolis(D_241480, 0x13);
    if (D_00241477 != D_0024148F) {
        record = D_00249064;
        for (i = 0; i < D_00249070; ++i, record += 0x20)
            record[0x1E] ^= 8;
    }
}
