// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_001DA5C0;
typedef struct { float x, y, w, h; } Rect;
extern Rect D_00245DE0;
typedef void (*Compute)(char *, Rect *, Rect *, int);

int uiRectangleWidgetGetComputedRectProperty_Metropolis(char *widget, float *a, float *b, float *c, float *d)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_001DA5C0)) {
        Rect input = D_00245DE0, result;
        Compute *methods = *(Compute **)(widget + 8);
        methods[8](widget, &input, &result, 1);
        *a = result.x;
        *b = result.y;
        *c = result.w;
        *d = result.h;
        return 1;
    }
    return 0;
}
