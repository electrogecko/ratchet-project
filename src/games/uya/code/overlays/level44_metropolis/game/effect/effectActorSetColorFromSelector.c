// shelf-compile-profile: g32_opt_stack_nosched1_ps2eeas_g32
// shelf-hoist-only: D_1DB680

/* Three views of the same eight RGB triples. The GP-relative address
 * resolves to 0x246F10 at runtime. Retail trusts nonnegative selectors. */
extern unsigned char D_1DB680[24];
extern unsigned char D_246F11[23], D_246F12[22];
extern void mobySetPackedColorRgb_Metropolis(void *moby, int color);

void effectActorSetColorFromSelector_Metropolis(unsigned char *moby, int selector)
{
    unsigned char *state = *(unsigned char **)(moby + 104);
    register unsigned red __asm__("$8") = 0;
    register unsigned green __asm__("$4") = 0;
    register unsigned blue __asm__("$3") = 0;

    if (selector >= 0) {
        register unsigned off __asm__("$2") = selector * 3U;
        register unsigned char *r __asm__("$4") = D_1DB680;
        register unsigned char *b __asm__("$3") = D_246F12;
        register unsigned char *g __asm__("$5") = D_246F11;

        red = r[off];
        blue = b[off];
        green = g[off];
    }

    if (!*(short *)(state + 352)) {
        register unsigned color __asm__("$5") = blue << 16;
        unsigned alpha = 0xff000000;
        register unsigned middle __asm__("$3") = green << 8;

        color |= alpha;
        color |= middle;
        mobySetPackedColorRgb_Metropolis(moby, color | red);
    }
}
