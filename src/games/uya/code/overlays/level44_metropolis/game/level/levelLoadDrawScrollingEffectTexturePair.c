// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAF84 D_001DAF88 D_001DDDD8 D_001DDDDC D_001DDDE0 D_001DDDE4 D_001DDDE8 D_001DDDEC D_001DDDF0 D_001DDDF4 D_001DDDF8 D_001DDDFC

extern int D_00240480, D_00240484;
extern int D_001DDDDC, D_001DDDE4, D_001DDDEC, D_001DDDF4, D_001DDDFC;
extern float D_001DDDD8, D_001DDDE0, D_001DDDE8, D_001DDDF0, D_001DDDF8;
extern float D_001DAF84, D_001DAF88;
extern double func_1321C8(float value);
extern int func_131C68(double a, double b);
extern double func_1316D8(double a, double b);
extern long vaGetEffectTex_Metropolis(int index);
extern void vaDrawSprite_Metropolis(float x, float y, float width, float height, int u, int v, int tw, int th, long color, long texture);

void levelLoadDrawScrollingEffectTexturePair_Metropolis(int index)
{
    double pos;
    register float delta __asm__("$f2");
    double zero;

    if (index < 0)
        return;
    if (!D_001DDDDC) {
        D_001DDDD8 = (float)D_00240480 * 2.0f;
        D_001DDDDC = 1;
    }
    if (!D_001DDDE4) {
        D_001DDDE0 = (float)D_00240480;
        D_001DDDE4 = 1;
    }
    if (!D_001DDDEC) {
        D_001DDDE8 = (float)D_00240484;
        D_001DDDEC = 1;
    }
    if (!D_001DDDF4) {
        D_001DDDF0 = D_001DDDD8;
        D_001DDDF4 = 1;
    }
    if (!D_001DDDFC) {
        D_001DDDF8 = (float)D_00240484 * 0.5f;
        D_001DDDFC = 1;
    }


    /* Test the absolute offset of each panel in order. The second
     * wrap uses the updated position of the first panel. */
    zero = 0;
    delta = D_001DAF88;
    D_001DAF84 += delta;
    D_001DDDF0 += delta;
    pos = func_1321C8(D_001DAF84);
    if (func_131C68(pos, zero) < 0)
        pos = func_1316D8(zero, pos);
    if (func_131C68(pos, func_1321C8(D_001DDDD8)) > 0)
        D_001DAF84 = D_001DDDF0 + D_001DDDD8;
    pos = func_1321C8(D_001DDDF0);
    if (func_131C68(pos, zero) < 0)
        pos = func_1316D8(zero, pos);
    if (func_131C68(pos, func_1321C8(D_001DDDD8)) > 0)
        D_001DDDF0 = D_001DAF84 + D_001DDDD8;

    vaDrawSprite_Metropolis(D_001DAF84, 0.0f, D_001DDDD8, (float)D_00240484,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(index));
    vaDrawSprite_Metropolis(D_001DDDF0, 0.0f, D_001DDDD8, (float)D_00240484,
                            0, 0, 256, 256, 0x69696969, vaGetEffectTex_Metropolis(index));
}
