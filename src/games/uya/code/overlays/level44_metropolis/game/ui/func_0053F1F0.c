// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAFCC D_001DAFC0 D_001DAFBC D_001DAFC8 D_001DAFF0

#include "metropolis_match_setup.h"

extern float D_001DAFCC, D_001DAFC0, D_001DAFBC, D_001DAFC8, D_001DAFF0;
extern int D_00240480, D_00240484;
extern void fontPrintScaled_Metropolis(float x, float y, float scale, long color, char *text, int length);
extern void font1PrintRightAligned_Metropolis(int x, int y, long color, char *text, int length);

/* Draw match options. Hidden rows retain their original vertical slots. */
void func_0053F1F0(void)
{
    int left = (int)(D_001DAFCC * D_00240480);
    int right = (int)((D_001DAFCC + D_001DAFC0) * D_00240480);
    int y;
    int i = 0;
    float height = D_00240484;
    float top = D_001DAFBC;

    if (!D_0034F680.hidden[0]) {
        y = (int)((top + D_001DAFC8 * i) * height);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.labels[0], -1);
        font1PrintRightAligned_Metropolis(right, y, 0x8066CCFF, D_0034F680.names[D_0034F680.map], -1);
    }
    i++;

    if (!D_0034F680.hidden[1]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.labels[1], -1);
        font1PrintRightAligned_Metropolis(right, y, 0x8066CCFF, D_0034F680.mode, -1);
    }
    i++;

    if (!D_0034F680.hidden[2]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.labels[2], -1);
        font1PrintRightAligned_Metropolis(right, y, 0x8066CCFF, D_0034F680.limit, -1);
    }
    i++;

    if (!D_0034F680.hidden[3]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.labels[3], -1);
        font1PrintRightAligned_Metropolis(right, y, 0x8066CCFF, D_0034F680.time, -1);
    }
    i++;

    if (!D_0034F680.hidden[4]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[0], -1);
    }
    i++;

    if (!D_0034F680.hidden[5]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[1], -1);
    }
    i++;

    if (!D_0034F680.hidden[6]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[2], -1);
    }
    i++;

    if (!D_0034F680.hidden[7]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[3], -1);
    }
    i++;

    if (!D_0034F680.hidden[8]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[4], -1);
    }
    i++;

    if (!D_0034F680.hidden[9]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[5], -1);
    }
    i++;

    if (!D_0034F680.hidden[10]) {
        y = (int)((D_001DAFBC + D_001DAFC8 * i) * D_00240484);
        fontPrintScaled_Metropolis(left, y, D_001DAFF0, 0x8066CCFF, D_0034F680.values[6], -1);
    }
}
