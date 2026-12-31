extern unsigned char *D_00248808;
extern int D_00248810;
extern void vaDeletePart_Metropolis(unsigned char *part);

void mode8Exit_Metropolis(void)
{
    int i;

    for (i = 0; i <= D_00248810; ++i) {
        unsigned char *part = D_00248808 + i * 0x40;
        if ((*(unsigned long *)part & 0x80FF) == 0xFF)
            vaDeletePart_Metropolis(part);
    }
}
