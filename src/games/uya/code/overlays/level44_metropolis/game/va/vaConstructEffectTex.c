// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef unsigned long Word;

Word vaConstructEffectTex_Metropolis(int base, int palette, int logWidth, int logHeight, int format)
{
    /* GS TEX0 uses 64-pixel units for the texture buffer width. */
    int blocks = logWidth - 6;
    Word tex;

    if (blocks < 0)
        blocks = 0;
    blocks = 1 << blocks;

    tex = base | ((Word)blocks << 14) | ((Word)format << 20)
        | ((Word)logWidth << 26) | ((Word)logHeight << 30);
    /* Enable texture alpha and select CLUT load mode 4. */
    return tex | ((Word)1 << 34) | ((Word)palette << 37) | ((Word)1 << 63);
}
