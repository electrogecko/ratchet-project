extern int D_1A5990[];
extern float D_00241300, D_00241304, D_00241308, D_0024130C;
extern float D_00241310, D_00241314, D_0024131C;
extern int D_00241318;

void renderApplyWideLayoutTuning_Metropolis(int wide)
{
    if (!wide) {
        D_1A5990[0] = 0;
        D_00241300 = 1;
        D_00241304 = 1;
        D_00241308 = 1;
        D_0024130C = 1.0f / 60;
        D_00241310 = 0.0002777777845f;
        D_00241314 = 0.00000462962953f;
        D_00241318 = 5;
        D_0024131C = 1.0f / 60;
    } else {
        D_1A5990[0] = 1;
        D_00241300 = 1.2f;
        D_00241304 = 1.44f;
        D_00241308 = 1.0f / 1.2f;
        /* Retail stores adjacent float values here and at 0x24131C. */
        D_0024130C = 0.0200000014f;
        D_00241310 = 0.000400000019f;
        D_00241314 = 0.000008f;
        D_00241318 = 6;
        D_0024131C = 0.02f;
    }
}
