// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {int pad; float *output; int data[10]; unsigned width, max;} Bar;

void guiProgressBarBehaviorSetCurrentValue_Metropolis(Bar *bar, unsigned value)
{
    unsigned n = value > bar->max ? bar->max : value;
    if ((float)bar->max == 0.0f) *bar->output = 0.0f;
    else *bar->output = ((float)n / (float)bar->max) * (float)bar->width;
}
