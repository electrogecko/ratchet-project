// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D9B08

typedef struct {
    float *position, *size;
    int pad;
    int *colors;
    float *enabled;
    char reserved[28];
    unsigned width;
    int spare, color;
} Progress;

extern int D_001D9B08;
extern void renderDrawScreenRectOutline_Metropolis(int, int, int, int, int, int *);

void guiProgressBarBehaviorRender_Metropolis(Progress *bar)
{
    int colors[2];
    float x, y, fill;
    int mode;
    float height;

    if (!*bar->enabled)
        return;

    x = bar->position[0];
    y = bar->position[1];
    mode = D_001D9B08;
    bar->size[0] = bar->size[0] > bar->width ? bar->width : bar->size[0];
    fill = bar->size[0];
    height = bar->size[1];

    colors[0] = bar->color;
    colors[1] = bar->color;
    renderDrawScreenRectOutline_Metropolis(x, y, x + bar->width, y + height, mode, colors);

    colors[0] = bar->colors[0];
    colors[1] = bar->colors[1];
    renderDrawScreenRectOutline_Metropolis(x, y, x + fill, y + height, mode, colors);
}
