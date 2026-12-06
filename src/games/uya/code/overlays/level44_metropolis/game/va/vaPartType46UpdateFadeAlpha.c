/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

extern void vaDeletePart_Metropolis(u8 *);

void vaPartType46UpdateFadeAlpha_Metropolis(u8 *a0) {
    if (--(*(s16 *)(a0 + 0xA)) == 0) {
        *(s16 *)(a0 + 0xA) = 2;
        *(u32 *)(a0 + 4) += 0xFF000000;
    }
    if ((*(u32 *)(a0 + 4) & 0xFF000000) == 0) {
        vaDeletePart_Metropolis(a0);
    }
}
