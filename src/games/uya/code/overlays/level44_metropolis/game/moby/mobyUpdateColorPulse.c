// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    short timer, returning;
    unsigned char base[3], peak[3], pad[2];
    short rise, fall;
} ColorPulse;
extern int vaFastDecTimeShort_Metropolis(short *);
extern void mobySetColorRgb_Metropolis(void *, int, int, int);

void mobyUpdateColorPulse_Metropolis(void *obj, ColorPulse *p)
{
    float t;
    int r, g, b;

    if (!p->timer)
        return;
    if (vaFastDecTimeShort_Metropolis(&p->timer)) {
        if (p->returning) {
            mobySetColorRgb_Metropolis(obj, p->base[0], p->base[1], p->base[2]);
            return;
        }
        p->timer = p->fall;
        p->returning = 1;
    }

    /* Zero peak channels keep their original values in both directions. */
    if (!p->returning) {
        t = (p->rise - (float)p->timer) / p->rise;
        if (p->peak[0])
            r = p->base[0] + (p->peak[0] - p->base[0]) * t;
        else
            r = p->base[0];
        if (p->peak[1])
            g = p->base[1] + (p->peak[1] - p->base[1]) * t;
        else
            g = p->base[1];
        if (p->peak[2])
            b = p->base[2] + (p->peak[2] - p->base[2]) * t;
        else
            b = p->base[2];
    } else {
        t = (p->fall - (float)p->timer) / p->fall;
        if (p->peak[0])
            r = p->peak[0] + (p->base[0] - p->peak[0]) * t;
        else
            r = p->base[0];
        if (p->peak[1])
            g = p->peak[1] + (p->base[1] - p->peak[1]) * t;
        else
            g = p->base[1];
        if (p->peak[2])
            b = p->peak[2] + (p->base[2] - p->peak[2]) * t;
        else
            b = p->base[2];
    }
    mobySetColorRgb_Metropolis(obj, r, g, b);
}
