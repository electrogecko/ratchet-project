// shelf-compile-profile: g8_opt_stack_nofollow_fpu2_divload_eeas_loop6_g0

typedef struct {
    float maximum, scale;
} RowMeasure;

extern void *func_11D534(void *dst, int byte, int size);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int group);
extern int uiGetPreloadedImageMenuCellString_Metropolis(void *menu, int column, int row);
extern int vaGetTextWidthFunc_Metropolis(const char *text, int length, float scale);
extern float D_00245DB8;

void uiFitPreloadedImageMenuColumns_Metropolis(int rows, int columns, float *scale, float *widths, float available)
{
    RowMeasure measures[32];
    float minimum = 1000.0f;
    int group, active;
    int i, j;
    float total, factor, width;

    func_11D534(measures, 0, sizeof(measures));
    /* Keep the two stack slots in retail order across the group lookup. */
    __asm__ ("" : "+m"(scale));
    group = 0;
    active = uiGetActiveGroupIndex_Metropolis();
    __asm__ ("" : "+m"(group) : "r"(active));
    switch (active) {
    case 0: group = 0; break;
    case 1: group = 1; break;
    case 2: group = 2; break;
    case 3: group = 3; break;
    }

    for (i = 0; i < columns; i++)
        widths[i] = 0.0f;
    for (i = 0; i < rows; i++) {
        float max;
        total = max = width = 0.0f;

        for (j = 0; j < columns; j++) {
            char *text = (char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(group), j, i);
            width = vaGetTextWidthFunc_Metropolis(text, -1, 1.0f) / D_00245DB8;

            total += width;
            if (width > max)
                max = width;
        }
        measures[i].scale = available / total;
        measures[i].maximum = max * measures[i].scale;
    }
    for (i = 0; i < rows; i++) {
        if (measures[i].scale < minimum)
            minimum = measures[i].scale;
    }
    for (i = 0; i < rows; i++) {
        measures[i].maximum *= minimum / measures[i].scale;
        measures[i].scale = minimum;
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < columns; j++) {
            char *text = (char *)uiGetPreloadedImageMenuCellString_Metropolis(
                vaGetPreLoadedImageBufferSource_Metropolis(group), j, i);
            width = vaGetTextWidthFunc_Metropolis(text, -1, measures[i].scale) / D_00245DB8;

            /* Retail indexes by row here, but clears and scales by column. */
            if (width > widths[i])
                widths[i] = width;
        }
    }

    total = 0.0f;
    for (i = 0; i < columns; i++)
        total += widths[i];
    factor = available / total;
    minimum *= factor;
    for (i = 0; i < columns; i++)
        widths[i] *= factor;
    *scale = minimum;
}
