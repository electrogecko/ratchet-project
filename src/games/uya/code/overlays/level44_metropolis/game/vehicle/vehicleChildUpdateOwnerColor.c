// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef unsigned char u8;
typedef struct { char pad[120]; int color; } Moby;

typedef struct {
    char pad[720];
    Moby *body;
    char gap[40];
    short type;
} Vehicle;

extern u8 D_00246448[8][3];
extern void mobySetColorRgb_Metropolis(Moby *, int, int, int);

void vehicleChildUpdateOwnerColor_Metropolis(Vehicle *v, int owner)
{
    int r, g, b;

    if (!owner) {
        if (!v->type) {
            r = 10; g = 10; b = 250;
        } else {
            r = 60; g = 60; b = 100;
        }
    } else if (owner == 1) {
        if (v->type == 1) {
            r = 120; g = 15; b = 0;
        } else if (!v->type) {
            r = 250; g = 10; b = 10;
        } else {
            r = 100; g = 60; b = 60;
        }
    } else {
        r = D_00246448[owner][0];
        g = D_00246448[owner][1];
        b = D_00246448[owner][2];
    }

    {
        /* Test the low halfword in the high half of the register. */
        unsigned int kind = (unsigned)v->type << 16;
        __asm__ ("" : "+r"(kind));
        if (!kind)
            v->body->color = (b << 16) | (g << 8) | r;
        else
            mobySetColorRgb_Metropolis(v->body, r, g, b);
    }
}
