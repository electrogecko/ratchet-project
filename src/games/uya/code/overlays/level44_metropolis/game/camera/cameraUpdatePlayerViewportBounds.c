// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

typedef unsigned char u8;
extern int D_00247EE8[4], D_247ED8[4], D_247EF8[4];
extern u8 D_0024A040[][1120];
extern int D_0024145C;

void cameraUpdatePlayerViewportBounds_Metropolis(int player)
{
    u8 *slot = D_0024A040[player];
    u8 *view = slot + 336;
    u8 *state = slot + 96;

    D_00247EE8[player] = 20;
    if (*(int *)(view + 260) == 17 || *(int *)(view + 260) == 18 || *(int *)(view + 256) == 114)
        D_00247EE8[player] = 52;
    if (*(int *)(view + 260) != 17 && *(float *)(slot + 8) > *(float *)(view + 280))
        D_00247EE8[player] = 20;
    if (D_0024145C == 6 && *(float *)(view + 64) > 485.7f && *(float *)(view + 64) < 570.7f &&
        *(float *)(view + 68) > 250.0f && *(float *)(view + 68) < 334.5f)
        D_00247EE8[player] = 52;

    D_247EF8[player] = D_00247EE8[player];
    D_00247EE8[player] |= 128;
    D_247ED8[player] = 180;

    /* The first set flag wins. With none set, reuse the previous mask. */
    if (view[302]) {
        *(int *)(state + 192) = 256;
        D_247ED8[player] |= 256;
    } else if (view[303]) {
        *(int *)(state + 192) = 2816;
        D_247ED8[player] |= 2816;
    } else if (view[304]) {
        *(int *)(state + 192) = 768;
        D_247ED8[player] |= 768;
    } else if (view[305]) {
        *(int *)(state + 192) = 3328;
        D_247ED8[player] |= 3328;
    } else if (view[306]) {
        *(int *)(state + 192) = 0;
        D_247ED8[player] = 180;
    } else {
        D_247ED8[player] |= *(int *)(state + 192);
    }
}
