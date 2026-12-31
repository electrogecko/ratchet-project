// shelf-compile-profile: g8_opt_stack_maskslots_ps2eeas_g8
// shelf-hoist-only: D_001DCD4C D_001DBF50

typedef unsigned char u8;
typedef unsigned int Color;

typedef struct {
    int links[8], pad[3];
    int index;
    Color target;
    int pad1[2], meter;
} State;

typedef struct {
    u8 pad[104];
    State *p;
    u8 pad2[12];
    Color color;
    u8 pad3[132];
} Moby;

extern Moby *D_001DCD4C, *D_002485DC;
extern u8 D_00246448[3], D_0024644B[3];
extern float D_001DBF50;
extern float randomFloatRange_Metropolis(float, float);
extern Color vaColorLerpFunc_Metropolis(Color, Color, float);

static inline Color rgb(u8 *p)
{
    return 0x80000000 | (p[2] << 16) | (p[1] << 8) | p[0];
}

static inline Color dim(u8 *p)
{
    return 0x80000000 | ((p[2] >> 2) << 16) | ((p[1] >> 2) << 8) | (p[0] >> 2);
}

void teamControlRefreshLinkedMobyColors_Metropolis(Moby *self, int reset)
{
    register Moby *obj __asm__("$18") = self;
    u8 *team0 = D_00246448, *team1 = D_0024644B;
    State *p = obj->p;
    float x = .5f;
    u8 *base = team0;
    Color color;
    int i;

    if (p->index < 0)
        return;

    {
        register int meter __asm__("$4") = p->meter;
        if (meter >= 0) {
            register Moby *list __asm__("$2") = D_001DCD4C;
            list += meter;
            __asm__ ("" : "+r"(list));
            x = *(float *)list->p;
            if (x > .5f)
                x += .0001f;
            if (x > 1.f)
                x = 1.f;
            if (x < 0.f)
                x = 0.f;
        }
    }

    color = 0x80ffffff;
    if (x < .5f) {
        base = team0;
        color = rgb(base);
    } else if (x > .5f) {
        base = team1;
        color = rgb(base);
    }

    if (reset) {
        p->target = color;
        obj->color = color;
    }

    if (p->target == obj->color && (x == 0.f || x == .5f || x == 1.f)) {
        p->target = color;
        if (color == obj->color) {
            if (x != .5f)
                p->target = dim(base);
            else
                p->target = 0x803f3f3f;
        }
    } else if (x < .5f && x > 0.f) {
        float t = x + .5f + randomFloatRange_Metropolis(-D_001DBF50, D_001DBF50);
        if (t > 1.f)
            t = 1.f;
        if (t < .5f)
            t = .5f;
        p->target = vaColorLerpFunc_Metropolis(rgb(team0), 0x80ffffff, t);
    } else if (x > .5f && x < 1.f) {
        float t = 1.f - x + .5f + randomFloatRange_Metropolis(-D_001DBF50, D_001DBF50);
        if (t > 1.f)
            t = 1.f;
        if (t < .5f)
            t = .5f;
        p->target = vaColorLerpFunc_Metropolis(rgb(team1), 0x80ffffff, t);
    }

    color = vaColorLerpFunc_Metropolis(obj->color, p->target, .07f);
    /* Snap to the target when the interpolated color stops changing. */
    if (color == obj->color)
        color = p->target;
    obj->color = color;

    __asm__ ("" : : : "memory");
    {
        int *ids = p->links;
        __asm__ ("" : "+r"(ids));

        for (i = 7; i >= 0; --i) {
            int index = *ids;
            if (index >= 0)
                D_002485DC[index].color = color;
            ++ids;
        }
    }
}
