/* shelf-compile-profile: opt_stack */

void permute3ByFlags_Metropolis(int *, int *, int *, int);

unsigned int packRgbBytesMaybeSwap_Metropolis(unsigned int a0, int a1) {
    if (a1 == 0) {
        return a0;
    } else {
        int sp0 = a0 & 0xFF;
        int sp4 = (int)(a0 & 0xFF00) >> 8;
        int sp8 = (a0 >> 16) & 0xFF;
        unsigned int a = a0 >> 24;
        permute3ByFlags_Metropolis(&sp0, &sp4, &sp8, a1);
        return (a << 24) | (sp8 << 16) | (sp4 << 8) | sp0;
    }
}
