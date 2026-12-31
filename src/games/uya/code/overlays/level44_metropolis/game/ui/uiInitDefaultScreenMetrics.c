// shelf-compile-profile: g8_opt_stack_fpu2_divadd_ps2eeas_g8
// shelf-hoist-only: D_001DA518 D_001DA51C D_001DA520 D_001DA524 D_001DA528 D_001DA52C D_001DA530 D_001DA534 D_001DA540 D_001DA544

extern float D_001DA518, D_001DA51C, D_001DA520, D_001DA524;
extern float D_001DA528, D_001DA52C, D_001DA530, D_001DA534, D_001DA540, D_001DA544;
extern void uiRefreshNormalizedScreenScale_Metropolis(void);
extern void fontGetCurrentMaxGlyphSize_Metropolis(void *, void *, int);

void uiInitDefaultScreenMetrics_Metropolis(int mode)
{
    float size[2];

    D_001DA51C = D_001DA518 = 1.0f;
    D_001DA520 = 0.0f;
    D_001DA524 = 0.0f;
    D_001DA528 = 512.0f;

    /* Other modes leave the previous height and reference dimensions intact. */
    switch (mode) {
    case 0:
        D_001DA530 = 512.0f;
        D_001DA534 = D_001DA52C = 416.0f;
        break;
    case 1:
        D_001DA530 = 512.0f;
        D_001DA534 = D_001DA52C = 448.0f;
        break;
    }

    uiRefreshNormalizedScreenScale_Metropolis();
    size[1] = size[0] = 0.0f;
    fontGetCurrentMaxGlyphSize_Metropolis(size, size + 1, 1);
    D_001DA540 = size[0] / D_001DA52C;
    D_001DA544 = (size[1] + size[0] * 0.5f) / D_001DA52C;
}
