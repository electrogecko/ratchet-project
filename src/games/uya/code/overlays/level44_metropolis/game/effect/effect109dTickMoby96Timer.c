/* shelf-compile-profile: shared */

void effect109dTickMoby96Timer_Metropolis(unsigned char *p)
{
    unsigned short v = *(unsigned short *)(p + 150);

    if (v < 0xffff)
    {
        *(unsigned short *)(p + 150) = v + 1;
    }
}
